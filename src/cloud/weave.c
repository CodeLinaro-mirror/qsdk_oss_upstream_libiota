// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/cloud/weave.h"

#include <limits.h>

#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "src/cloud/weave_dispatch.h"
#include "src/cloud/weave_encoding.h"
#include "src/cloud/weave_http.h"
#include "src/cloud/weave_oauth.h"
#include "src/cloud/weave_register.h"
#include "src/jsmn_utils.h"
#include "src/json_encoder.h"
#include "src/log.h"
#include "third_party/jsmn/jsmn.h"

#define COMMAND_BUFFER_LEN 4096
#define STATE_BUFFER_LEN 4096

static const char kWeaveServiceUrl[] = "https://www.googleapis.com/weave/v1";
static const char kCommandsPiece[] = "commands";
static const char kDevicesPiece[] = "devices";
static const char kQueuePiece[] = "queue";

static bool is_http_auth_failure_(const IotaHttpClientResponse* response) {
  return response->status_code == 401;
}

static bool is_http_transport_failure_(const IotaHttpClientResponse* response) {
  return response->status_code >= 500 && response->status_code < 600;
}

static bool is_http_success_(const IotaHttpClientResponse* response) {
  return response->status_code >= 100 && response->status_code < 400;
}

static void initiate_oauth_refresh_(IotaWeaveCloud* cloud) {
  cloud->oauth_state = kIotaWeaveCloudOAuthStateExpired;
}

static void initiate_command_queue_fetch_(IotaWeaveCloud* cloud) {
  cloud->cmdq_fetch_state = kIotaWeaveCloudCommandQueueFetchStateUnknown;
}

IotaWeaveCloud iota_weave_cloud(IotaSettings* settings,
                                IotaDevice* device,
                                IotaHttpClientProvider* httpc,
                                IotaTimeProvider* time) {
  IotaWeaveCloudState state = kIotaWeaveCloudStateUnknown;
  if (strlen(settings->oauth2_refresh_token) > 0) {
    state = kIotaWeaveCloudStateRegistrationComplete;
  }
  IotaWeaveCloud cloud = (IotaWeaveCloud){
      .state = state,
      .settings = settings,
      .device = device,
      .httpc = httpc,
      .time = time,
      .command_queue = iota_weave_local_command_queue_create(),
  };
  if (iota_weave_cloud_is_access_expired(&cloud)) {
    cloud.oauth_state = kIotaWeaveCloudOAuthStateExpired;
  } else {
    // Verify registered.
    cloud.oauth_state = kIotaWeaveCloudOAuthStateReady;
  }
  return cloud;
}

void iota_weave_cloud_destroy(IotaWeaveCloud* cloud) {
  if (cloud->command_queue != NULL) {
    iota_weave_local_command_queue_destroy(cloud->command_queue);
    cloud->command_queue = NULL;
  }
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

  time_t now_ticks = cloud->time->get_ticks(cloud->time);

  time_t next_oauth = iota_http_backoff_state_next_retry(&cloud->oauth_backoff);
  if (next_oauth > now_ticks) {
    return false;
  }

  // Expire OAuth2
  if (cloud->oauth_state == kIotaWeaveCloudOAuthStateReady) {
    if (iota_weave_cloud_is_access_expired(cloud)) {
      IOTA_LOG_INFO("OAuth Token Expired\n");
      initiate_oauth_refresh_(cloud);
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

  time_t next_weave = iota_http_backoff_state_next_retry(&cloud->weave_backoff);
  if (next_weave > now_ticks) {
    return false;
  }

  if (iota_weave_local_command_queue_has_results_to_send(
          cloud->command_queue)) {
    iota_weave_cloud_dispatch_command_results(cloud);
    return true;
  }

  if (iota_weave_cloud_should_update_device_state(cloud)) {
    iota_weave_cloud_update_device_state(cloud);
    return true;
  }

  if (iota_weave_cloud_should_poll_command_queue(cloud)) {
    iota_weave_cloud_get_command_queue(cloud);
    return true;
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
    // Do not fetch the command queue if a command result is pending sync.
    // We may want to consider tracking recent command ids in the event of
    // eventual consistency.
    if (iota_weave_local_command_queue_has_results_pending(
            cloud->command_queue)) {
      return false;
    }
    if (cloud->command_queue->pending_commands) {
      return true;
    }
    if (cloud->cmdq_next_poll != 0) {
      return cloud->time->get_ticks(cloud->time) >= cloud->cmdq_next_poll;
    }
  }
  return false;
}

bool iota_weave_cloud_should_update_device_state(IotaWeaveCloud* cloud) {
  switch (cloud->device_state) {
    case kIotaWeaveCloudStateUnknown:
      // Initial full sync.
      return true;
    case kIotaWeaveCloudDeviceStateFullSyncComplete:
    case kIotaWeaveCloudDeviceStateComplete:
      return cloud->synced_state_version !=
             iota_device_get_state_version(cloud->device);
    default:
      return false;
  }
}

static size_t oauth_refresh_callback_(IotaHttpClientResponse* response,
                                      IotaHttpClientError* error,
                                      void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  IotaConstBuffer result_bytes =
      iota_const_buffer(response->data, response->data_size);

  if (is_http_success_(response)) {
    iota_http_backoff_state_set_success(&cloud->oauth_backoff);
  } else {
    iota_http_backoff_state_add_failure(&cloud->oauth_backoff, cloud->time);
    initiate_oauth_refresh_(cloud);
    return response->data_size;
  }

  IotaConstBuffer access_token;
  int32_t expires_in;
  if (!iota_weave_get_refresh_oauth_results(&result_bytes, &access_token,
                                            &expires_in)) {
    iota_http_backoff_state_add_failure(&cloud->oauth_backoff, cloud->time);
    return response->data_size;
  }

  time_t now = cloud->time->get(cloud->time);
  IotaStatus access_status = iota_settings_set_oauth2_access_token(
      cloud->settings, &access_token, now + expires_in);

  if (!iota_status_is_success(access_status)) {
    // TODO(jmccullough): Error pathway for a failure to write down the access
    // token.
    iota_http_backoff_state_add_failure(&cloud->oauth_backoff, cloud->time);
    initiate_oauth_refresh_(cloud);
    return response->data_size;
  }

  cloud->oauth_state = kIotaWeaveCloudOAuthStateReady;
  return response->data_size;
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
  cloud->httpc->send_request(cloud->httpc, request, oauth_refresh_callback_,
                             cloud);

  return kIotaStatusSuccess;
}

static size_t patch_command_state_callback_(IotaHttpClientResponse* response,
                                            IotaHttpClientError* error,
                                            void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  if (is_http_success_(response)) {
    iota_http_backoff_state_set_success(&cloud->weave_backoff);
  } else {
    if (is_http_auth_failure_(response)) {
      initiate_oauth_refresh_(cloud);
    } else if (is_http_transport_failure_(response)) {
      iota_http_backoff_state_add_failure(&cloud->weave_backoff, cloud->time);
    } else {
      // Fatal error
      // TODO(jmccullough): notify something about fatal errors?
      IOTA_LOG_ERROR(
          "Fatal error handling command state change: status_code=%d "
          "response=%s\n",
          response->status_code, response->data);
      cloud->command_queue->active_command.state =
          kIotaWeaveCommandStateComplete;
      return response->data_size;
    }
    // Force a re-sync after oauth or http transport retry.
    cloud->command_queue->active_command.state = kIotaWeaveCommandStateExecuted;
    return response->data_size;
  }
  cloud->command_queue->active_command.state = kIotaWeaveCommandStateComplete;

  IOTA_LOG_DEBUG("command_state response: %s\n", response->data);

  return response->data_size;
}

IotaStatus iota_weave_cloud_dispatch_command_results(IotaWeaveCloud* cloud) {
  // TODO(jmccullough): check for valid id.
  IotaWeaveCommand* command = &cloud->command_queue->active_command;
  IOTA_LOG_INFO("Updating Command Status %s\n", command->id_bytes);

  const char* url_parts[] = {kWeaveServiceUrl, kCommandsPiece,
                             command->id_bytes};

  char data_bytes[STATE_BUFFER_LEN] = {0};
  IotaBuffer data_buf =
      iota_buffer((uint8_t*)data_bytes, 0, sizeof(data_bytes) - 1);

  // TODO(jmccullough): Real state.
  IotaJsonObjectPair object_bits[] = {
      iota_json_object_pair(
          "id", iota_json_string_with_length(command->id_bytes,
                                             command->id_buf.length)),
      iota_json_object_pair("state", iota_json_string("done")),
  };

  IotaJsonObject command_object = iota_json_object(
      object_bits, iota_json_object_pair_count(sizeof(object_bits)));
  if (!iota_json_encode_object(&command_object, &data_buf)) {
    // TODO(jmccullough): kick into error state.
    return kIotaStatusBufferTooSmall;
  }

  cloud->command_queue->active_command.state = kIotaWeaveCommandStatePending;

  IotaStatus send_status = iota_weave_cloud_send_patch_with_oauth_(
      cloud, url_parts, sizeof(url_parts) / sizeof(url_parts[0]), &data_buf,
      patch_command_state_callback_);

  if (!iota_status_is_success(send_status)) {
    // TODO(jmccullough): kick into error state.
    return send_status;
  }

  return kIotaStatusSuccess;
}

static size_t get_command_queue_callback_(IotaHttpClientResponse* response,
                                          IotaHttpClientError* error,
                                          void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  time_t next_poll = cloud->time->get_ticks(cloud->time) +
                     kIotaWeaveCloudCommandQueuePollingIntervalSeconds;

  if (is_http_success_(response)) {
    iota_http_backoff_state_set_success(&cloud->weave_backoff);
  } else {
    if (is_http_auth_failure_(response)) {
      initiate_oauth_refresh_(cloud);
      initiate_command_queue_fetch_(cloud);
    } else if (is_http_transport_failure_(response)) {
      iota_http_backoff_state_add_failure(&cloud->weave_backoff, cloud->time);
      initiate_command_queue_fetch_(cloud);
    } else {
      // Try again later after a fatal error.
      IOTA_LOG_ERROR(
          "Error fetching command queue.  status_code=%d, response=%s\n",
          response->status_code, response->data);
      cloud->cmdq_fetch_state = kIotaWeaveCloudCommandQueueFetchStateComplete;
      cloud->cmdq_next_poll = next_poll;
      return response->data_size;
    }
    return response->data_size;
  }

  cloud->cmdq_fetch_state = kIotaWeaveCloudCommandQueueFetchStateComplete;
  cloud->cmdq_next_poll = next_poll;

  IOTA_LOG_INFO("command_queue: %s\n", response->data);
  IotaConstBuffer data_buf =
      iota_const_buffer(response->data, response->data_size);

  // TODO(jmccullough): Handle errors.

  int commands_index = -1;

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, &data_buf);
  if (!iota_status_is_success(tokenize_status)) {
    return response->data_size;
  }

  // TODO(jmccullough): Array support.
  IotaField fields[] = {
      iota_field_index("commands", &commands_index, kIotaFieldOptional),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  if (!iota_status_is_success(scan_status) || commands_index < 0) {
    IOTA_LOG_INFO("No commands found in queue\n");
    return response->data_size;
  }

  // TODO(jmccullough): Filter out non-queued commands (e.g. error).

  // Track whether there are multiple commands so that we can follow up after
  // completing the latest outstanding command.
  int first_command_index = -1;
  bool has_multiple_commands = false;
  // Assuming all actual commands will be parented to the array at
  // commands_index.
  for (int i = commands_index + 1; i < json_context.token_count; ++i) {
    if (json_context.tokens[i].parent == commands_index) {
      if (first_command_index >= 0) {
        has_multiple_commands = true;
        break;
      } else {
        first_command_index = i;
      }
    }
  }

  if (first_command_index >= 0) {
    IotaConstBuffer command = iota_const_buffer_slice(
        &data_buf, json_context.tokens[first_command_index].start,
        json_context.tokens[first_command_index].end -
            json_context.tokens[first_command_index].start);
    IotaStatus dispatch_status = iota_weave_dispatch(
        cloud->device, &command, &cloud->command_queue->active_command);
    IOTA_LOG_INFO("Dispatch[%d] result: %d\n", first_command_index,
                  dispatch_status);
    cloud->command_queue->pending_commands = has_multiple_commands;
  }

  return response->data_size;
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
      iota_http_form_value_count(sizeof(values)), get_command_queue_callback_);

  if (!iota_status_is_success(send_status)) {
    // TODO(jmccullough): kick into error state.
    return send_status;
  }

  return kIotaStatusSuccess;
}

IotaStatus iota_weave_cloud_encode_full_device_state(IotaWeaveCloud* cloud,
                                                     IotaBuffer* buffer) {
  IotaWeaveEncoderContext state_context = {.device = cloud->device};
  IotaJsonValue state_object =
      iota_weave_cloud_device_state_value_(&state_context);
  if (!iota_json_encode_value(&state_object, buffer)) {
    return kIotaStatusBufferTooSmall;
  }
  return kIotaStatusSuccess;
}

IotaStatus iota_weave_cloud_encode_partial_device_state(
    IotaWeaveCloud* cloud,
    IotaStateVersion since_version,
    IotaBuffer* buffer) {
  IotaWeaveEncoderContext state_context = {
      .device = cloud->device, .since = since_version, .partial = true};

  IotaJsonValue state_object =
      iota_weave_cloud_device_state_value_(&state_context);
  if (!iota_json_encode_value(&state_object, buffer)) {
    return kIotaStatusBufferTooSmall;
  }
  return kIotaStatusSuccess;
}

static size_t patch_device_state_callback_(IotaHttpClientResponse* response,
                                           IotaHttpClientError* error,
                                           void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  if (is_http_success_(response)) {
    iota_http_backoff_state_set_success(&cloud->weave_backoff);
  } else {
    if (is_http_auth_failure_(response)) {
      initiate_oauth_refresh_(cloud);
    } else if (is_http_transport_failure_(response)) {
      iota_http_backoff_state_add_failure(&cloud->weave_backoff, cloud->time);
    } else {
      // TODO(jmccullough): What do do on fatal errors?
      IOTA_LOG_ERROR("Device state fatal error, status_code=%d\n",
                     response->status_code);
      // Pretend it worked.
      // TODO(jmccullough): stick this in a function.
      if (cloud->device_state == kIotaWeaveCloudDeviceStateFullSyncPending) {
        cloud->device_state = kIotaWeaveCloudDeviceStateFullSyncComplete;
      } else {
        cloud->device_state = kIotaWeaveCloudDeviceStateComplete;
      }
      cloud->synced_state_version = cloud->pending_state_version;
      return response->data_size;
    }

    // Reset sync state to base if in the initial full sync, or to prior
    // version.
    if (cloud->device_state == kIotaWeaveCloudDeviceStateFullSyncPending) {
      cloud->device_state = kIotaWeaveCloudDeviceStateUnknown;
    } else {
      cloud->device_state = kIotaWeaveCloudDeviceStateComplete;
      cloud->pending_state_version = cloud->synced_state_version;
    }

    return response->data_size;
  }

  if (cloud->device_state == kIotaWeaveCloudDeviceStateFullSyncPending) {
    cloud->device_state = kIotaWeaveCloudDeviceStateFullSyncComplete;
  } else {
    cloud->device_state = kIotaWeaveCloudDeviceStateComplete;
  }
  cloud->synced_state_version = cloud->pending_state_version;

  IOTA_LOG_DEBUG("device_state response: %s\n", response->data);

  return response->data_size;
}

IotaStatus iota_weave_cloud_update_device_state(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Updating Device State\n");

  const char* url_parts[] = {kWeaveServiceUrl, kDevicesPiece,
                             cloud->settings->device_id};

  char data_bytes[STATE_BUFFER_LEN] = {0};
  IotaBuffer data_buf =
      iota_buffer((uint8_t*)data_bytes, 0, sizeof(data_bytes) - 1);

  // Record the pending version first.  If any changes race with the encoding,
  // we will still be correct.
  cloud->pending_state_version = iota_device_get_state_version(cloud->device);

  // Initiate full sync from unknown state
  if (cloud->device_state == kIotaWeaveCloudDeviceStateUnknown) {
    IotaStatus encode_status =
        iota_weave_cloud_encode_full_device_state(cloud, &data_buf);
    if (!iota_status_is_success(encode_status)) {
      // TODO(jmccullough): kick into error state.
      return encode_status;
    }
    cloud->device_state = kIotaWeaveCloudDeviceStateFullSyncPending;
  } else {
    IotaStatus encode_status = iota_weave_cloud_encode_partial_device_state(
        cloud, cloud->synced_state_version, &data_buf);
    if (!iota_status_is_success(encode_status)) {
      // TODO(jmccullough): kick into error state.
      return encode_status;
    }
    cloud->device_state = kIotaWeaveCloudDeviceStatePending;
  }

  IotaStatus send_status = iota_weave_cloud_send_patch_with_oauth_(
      cloud, url_parts, sizeof(url_parts) / sizeof(url_parts[0]), &data_buf,
      patch_device_state_callback_);

  if (!iota_status_is_success(send_status)) {
    // TODO(jmccullough): kick into error state.
    return send_status;
  }

  return kIotaStatusSuccess;
}
