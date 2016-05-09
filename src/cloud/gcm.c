// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/gcm.h"

#include <stdio.h>

#include "iota/json_parser.h"
#include "iota/provider/httpc.h"
#include "iota/settings.h"
#include "src/cloud/gcm_state_machine.h"
#include "src/log.h"

// TODO(mcolagrosso): STOPSHIP change URLs to prod versions when ready.
static const char kGcmRegisterUrl[] =
    "https://fcm.googleapis.com/staging/fcm/connect/subscribe";
static const char kGcmConnectUrl[] =
    "https://fcm.googleapis.com/staging/fcm/connect/bind";

// TODO(mcolagrosso): Make GCM registration the Weave server's responsibility so
// this can be removed.
// The entity that is allowed to send notifications to the device.
static const char kAuthorizedEntity[] = "800881107873";

// The JSON field in the GCM registration response.
static const char kGcmRegistrationIdName[] = "token";

static bool iota_gcm_get_gcm_registration_id_(
    const IotaConstBuffer* result_json,
    IotaConstBuffer* gcm_registration_id) {
  if (result_json == NULL || gcm_registration_id == NULL) {
    return false;
  }

  *gcm_registration_id = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!iota_status_is_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array(kGcmRegistrationIdName, gcm_registration_id,
                            kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return iota_status_is_success(scan_status);
}

static size_t iota_gcm_handle_register_(IotaHttpClientResponse* response,
                                        IotaHttpClientError* error,
                                        void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  if (!is_iota_http_success(response)) {
    IOTA_LOG_ERROR("Error regisitering with GCM: status_code=%d response=%s\n",
                   response->status_code, response->data);
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff, cloud->time);
    return response->data_size;
  }

  IotaConstBuffer result_bytes =
      iota_const_buffer(response->data, response->data_size);

  IotaConstBuffer gcm_registration_id;
  if (!iota_gcm_get_gcm_registration_id_(&result_bytes, &gcm_registration_id)) {
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff, cloud->time);
    return response->data_size;
  }

  IotaStatus settings_status = iota_settings_set_gcm_registration_id(
      cloud->settings, &gcm_registration_id);

  if (!iota_status_is_success(settings_status)) {
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff, cloud->time);
    return response->data_size;
  }

  iota_http_backoff_state_set_success(&cloud->gcm_backoff);
  iota_gcm_state_disconnected(&cloud->gcm_fsm);
  IOTA_LOG_INFO("Registering with GCM succeeded\n");
  return response->data_size;
}

IotaStatus iota_gcm_register(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Registering with GCM\n");
  char payload_bytes[256];
  snprintf(payload_bytes, 256, "authorizedEntity=%s", kAuthorizedEntity);

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodPost, kGcmRegisterUrl, payload_bytes);
  cloud->httpc->send_request(cloud->httpc, request, iota_gcm_handle_register_,
                             cloud);

  iota_gcm_state_registration_pending(&cloud->gcm_fsm);
  return kIotaStatusSuccess;
}

// TODO(mcolagrosso): Implement.
IotaStatus iota_gcm_connect(IotaWeaveCloud* cloud) {
  iota_http_backoff_state_add_failure(&cloud->gcm_backoff, cloud->time);
  return kIotaStatusSuccess;
}
