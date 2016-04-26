// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave.h"

#include <limits.h>

#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "platform/common/weave_http.h"
#include "platform/common/weave_oauth.h"
#include "platform/common/weave_register.h"
#include "src/jsmn_utils.h"
#include "src/json_encoder.h"
#include "src/log.h"
#include "third_party/jsmn/jsmn.h"

static const char kWeaveServiceUrl[] = "https://www.googleapis.com/weave/v1";
static const char kCommandsPiece[] = "commands";
static const char kQueuePiece[] = "queue";

IotaWeaveCloud iota_weave_cloud(IotaSettings* settings,
                                IotaDevice* device,
                                IotaHttpClientProvider* httpc,
                                IotaTimeProvider* time) {
  IotaWeaveCloudState state = kIotaWeaveCloudStateUnknown;
  if (strlen(settings->oauth2_refresh_token) > 0) {
    state = kIotaWeaveCloudStateRegistrationComplete;
  }
  IotaWeaveCloud cloud = (IotaWeaveCloud){.state = state,
                                          .settings = settings,
                                          .device = device,
                                          .httpc = httpc,
                                          .time = time};
  if (iota_weave_cloud_is_access_expired(&cloud)) {
    cloud.oauth_state = kIotaWeaveCloudOAuthStateExpired;
  } else {
    // Verify registered.
    cloud.oauth_state = kIotaWeaveCloudOAuthStateReady;
  }
  return cloud;
}

bool iota_weave_cloud_run_once(IotaWeaveCloud* cloud) {
  // TODO(jmccullough): local interactions first.
  // Cloud interactions.

  // If OAuth is not ready or expired, it is unconfigured and there is nothing
  // to do.
  if (!iota_weave_cloud_is_registered(cloud) ||
      cloud->oauth_state == kIotaWeaveCloudOAuthStateUnknown) {
    return false;
  }

  // Expire OAuth2
  if (cloud->oauth_state == kIotaWeaveCloudOAuthStateReady) {
    if (iota_weave_cloud_is_access_expired(cloud)) {
      IOTA_LOG_INFO("OAuth Token Expired\n");
      cloud->oauth_state = kIotaWeaveCloudOAuthStateExpired;
    }
  }

  if (cloud->oauth_state == kIotaWeaveCloudOAuthStateExpired) {
    // OAuth refresh blocks additional work.
    iota_weave_cloud_refresh_oauth(cloud);
    return true;
  }

  if (cloud->oauth_state != kIotaWeaveCloudOAuthStateReady) {
    return false;
  }

  if (iota_weave_cloud_should_poll_command_queue(cloud)) {
    iota_weave_cloud_get_command_queue(cloud);
    return false;
  }

  return false;
}

bool iota_weave_cloud_is_access_expired(IotaWeaveCloud* cloud) {
  return iota_weave_cloud_is_registered(cloud) &&
         (cloud->settings->oauth2_expiration_time <=
          cloud->time->get(cloud->time));
}

bool iota_weave_cloud_should_poll_command_queue(IotaWeaveCloud* cloud) {
  if (cloud->cmdq_fetch_state == kIotaWeaveCloudCommandQueueFetchStateUnknown) {
    return true;
  }
  if (cloud->cmdq_fetch_state ==
      kIotaWeaveCloudCommandQueueFetchStateComplete) {
    if (cloud->cmdq_next_poll != 0) {
      return cloud->time->get_ticks(cloud->time) >= cloud->cmdq_next_poll;
    }
  }
  return false;
}

static void iota_weave_cloud_oauth_refresh_(IotaHttpClientResponse* response,
                                            IotaHttpClientError* error,
                                            void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  IotaConstBuffer result_bytes =
      iota_const_buffer(response->data, response->data_size);

  IotaConstBuffer access_token;
  int32_t expires_in;
  if (!iota_weave_get_refresh_oauth_results(&result_bytes, &access_token,
                                            &expires_in)) {
    // XXX Error pathway?
    return;
  }

  time_t now = cloud->time->get(cloud->time);
  IotaStatus access_status = iota_settings_set_oauth2_access_token(
      cloud->settings, &access_token, now + expires_in);

  if (!iota_status_is_success(access_status)) {
    // XXX Error pathway.
  }

  cloud->oauth_state = kIotaWeaveCloudOAuthStateReady;
}

IotaStatus iota_weave_cloud_refresh_oauth(IotaWeaveCloud* cloud) {
  uint8_t payload_bytes[2048];
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  if (!iota_weave_build_refresh_oauth_request(cloud->settings, &payload_buf)) {
    return kIotaStatusOAuthRefreshFailed;
  }

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodPost,
      "https://accounts.google.com/o/oauth2/token", (const char*)payload_bytes);

  cloud->httpc->add_request_header(cloud->httpc, request, "Content-Type",
                                   "application/x-www-form-urlencoded");

  cloud->oauth_state = kIotaWeaveCloudOAuthStatePending;
  IOTA_LOG_INFO("Sending OAuth Refresh Request\n");
  cloud->httpc->send_request(cloud->httpc, request,
                             iota_weave_cloud_oauth_refresh_, cloud);

  return kIotaStatusSuccess;
}

static void iota_weave_cloud_get_command_queue_callback_(
    IotaHttpClientResponse* response,
    IotaHttpClientError* error,
    void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  cloud->cmdq_fetch_state = kIotaWeaveCloudCommandQueueFetchStateComplete;
  cloud->cmdq_next_poll = cloud->time->get_ticks(cloud->time) +
                          kIotaWeaveCloudCommandQueuePollingIntervalSeconds;

  // TODO(jmccullough): Handle errors.
}

IotaStatus iota_weave_cloud_get_command_queue(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Fetching Command Queue\n");
  const char* url_parts[] = {kWeaveServiceUrl, kCommandsPiece, kQueuePiece};

  IotaHttpFormValue values[] = {
      iota_http_form_value("deviceId", cloud->settings->device_id),
  };

  // TODO(jmccullough): Should be predicated on actually sending the request.
  cloud->cmdq_fetch_state = kIotaWeaveCloudCommandQueueFetchStatePending;
  // The next polling time is set on query completion.
  cloud->cmdq_next_poll = 0;

  IotaStatus send_status = iota_weave_cloud_send_get_with_oauth_(
      cloud, url_parts, sizeof(url_parts) / sizeof(url_parts[0]), values,
      iota_http_form_value_count(sizeof(values)),
      iota_weave_cloud_get_command_queue_callback_);

  if (!iota_status_is_success(send_status)) {
    // TODO(jmccullough): kick into error state.
    return send_status;
  }

  return kIotaStatusSuccess;
}
