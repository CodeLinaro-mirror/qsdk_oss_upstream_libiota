// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/gcm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/http_util.h"
#include "iota/provider/httpc.h"
#include "iota/settings.h"
#include "src/cloud/gcm_state_machine.h"
#include "src/log.h"

#define GCM_URL_BUFFER_LEN 512

// TODO(mcolagrosso): STOPSHIP change URLs to prod versions when ready.
static const char kGcmRootUrl[] = "https://fcm.googleapis.com";
static const char kGcmRegisterPath[] = "staging/fcm/connect/subscribe";
static const char kGcmConnectPath[] = "staging/fcm/connect/bind";

// TODO(mcolagrosso): Make GCM registration the Weave server's responsibility so
// this can be removed.
// The entity that is allowed to send notifications to the device.
static const char kAuthorizedEntity[] = "800881107873";

// The GCM field name for authorized entities in the register request.
static const char kGcmAuthorizedEntityName[] = "authorizedEntity";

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
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaConstBuffer result_bytes = iota_const_buffer(
      response->data, iota_buffer_get_length(&response->data_buf));

  IotaConstBuffer gcm_registration_id;
  if (!iota_gcm_get_gcm_registration_id_(&result_bytes, &gcm_registration_id)) {
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff, cloud->time);
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaStatus settings_status = iota_settings_set_gcm_registration_id(
      cloud->settings, &gcm_registration_id);

  if (!iota_status_is_success(settings_status)) {
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff, cloud->time);
    return iota_buffer_get_length(&response->data_buf);
  }

  iota_http_backoff_state_set_success(&cloud->gcm_backoff);
  iota_gcm_state_set_disconnected(&cloud->gcm_fsm);
  IOTA_LOG_INFO("Registering with GCM succeeded\n");
  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus iota_gcm_register(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Registering with GCM\n");

  char url_bytes[GCM_URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);

  const char* url_parts[] = {kGcmRootUrl, kGcmRegisterPath};

  IotaStatus url_status =
      iota_http_build_url(url_parts, sizeof(url_parts) / sizeof(url_parts[0]),
                          NULL /* url_params */, 0, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  IotaHttpFormValue values[] = {
      iota_http_form_value(kGcmAuthorizedEntityName, kAuthorizedEntity),
  };

  uint8_t payload_bytes[256] = {};
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  if (!iota_http_form_encode(values, iota_http_form_value_count(sizeof(values)),
                             &payload_buf)) {
    IOTA_LOG_ERROR(
        "GCM register: Failed to encode registration request for authorized "
        "entity: %s\n",
        kAuthorizedEntity);
    return kIotaStatusGcmRegistrationRequestCreationFailed;
  }

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodPost, url_bytes, (const char*)payload_bytes);

  iota_gcm_state_set_registration_pending(&cloud->gcm_fsm);
  cloud->httpc->send_request(cloud->httpc, request, iota_gcm_handle_register_,
                             cloud);

  return kIotaStatusSuccess;
}

static size_t iota_gcm_handle_connect_stream_(IotaHttpClientResponse* response,
                                              IotaHttpClientError* error,
                                              void* user_data) {
  // GCM messages are of the form <integer length><newline><payload body>.
  char* gcm_payload_length_token = strtok((char*)response->data, "\n");
  if (gcm_payload_length_token == NULL) {
    IOTA_LOG_ERROR("GCM connect: Failed to parse response data length: %s\n",
                   response->data);
    return iota_buffer_get_length(&response->data_buf);
  }

  int gcm_payload_length = atoi(gcm_payload_length_token);
  if (gcm_payload_length <= 0) {
    IOTA_LOG_ERROR(
        "GCM connect: Failed to parse response data length: %d from token: "
        "%s\n",
        gcm_payload_length, gcm_payload_length_token);
    return iota_buffer_get_length(&response->data_buf);
  }

  char gcm_payload_bytes[2048] = {};
  if (gcm_payload_length >= sizeof(gcm_payload_bytes)) {
    IOTA_LOG_ERROR(
        "GCM connect: Message payload size %d too big for buffer size %d.\n",
        gcm_payload_length, (int)sizeof(gcm_payload_bytes));
    return iota_buffer_get_length(&response->data_buf);
  }

  char* gcm_payload_body_token = strtok(NULL, "");
  if (gcm_payload_body_token == NULL) {
    IOTA_LOG_ERROR("GCM connect: Expected %d-byte payload but got NULL.\n",
                   gcm_payload_length);
    return iota_buffer_get_length(&response->data_buf);
  }

  if (strnlen(gcm_payload_body_token, sizeof(gcm_payload_bytes)) ==
      sizeof(gcm_payload_bytes)) {
    IOTA_LOG_ERROR(
        "GCM connect: Actual message payload size is too big. Size is at least "
        "%d. Expected only %d.\n",
        (int)sizeof(gcm_payload_bytes), gcm_payload_length);
    return iota_buffer_get_length(&response->data_buf);
  }

  strncpy(gcm_payload_bytes, gcm_payload_body_token, gcm_payload_length);
  gcm_payload_bytes[gcm_payload_length] = '\0';

  IotaConstBuffer gcm_payload_const_buffer = {};
  iota_const_buffer_init(&gcm_payload_const_buffer,
                         (const uint8_t*)gcm_payload_bytes, gcm_payload_length);

  IOTA_LOG_DEBUG("GCM connect: Received %d-byte payload: %s\n",
                 (int)gcm_payload_const_buffer.length,
                 gcm_payload_const_buffer.bytes);
  // TODO(mcolagrosso): Handle GCM payload.

  return iota_buffer_get_length(&response->data_buf);
}

static size_t iota_gcm_handle_connect_complete_(
    IotaHttpClientResponse* response,
    IotaHttpClientError* error,
    void* user_data) {
  IOTA_LOG_DEBUG("GCM connect: Reponse completed with status code: %d\n",
                 response->status_code);
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  iota_gcm_state_set_disconnected(&cloud->gcm_fsm);
  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus iota_gcm_connect(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Connecting to GCM\n");

  IotaHttpFormValue registration_value = iota_http_form_value(
      kGcmRegistrationIdName, cloud->settings->gcm_registration_id);

  char url_bytes[GCM_URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);

  const char* url_parts[] = {kGcmRootUrl, kGcmConnectPath};

  IotaStatus url_status =
      iota_http_build_url(url_parts, sizeof(url_parts) / sizeof(url_parts[0]),
                          &registration_value, 1, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  IOTA_LOG_INFO("Sending GCM connect request to url: %s\n", url_bytes);
  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodGet, url_bytes, NULL /* payload */);
  cloud->httpc->set_stream_response_callback(cloud->httpc, request,
                                             iota_gcm_handle_connect_stream_);
  cloud->httpc->send_request(cloud->httpc, request,
                             iota_gcm_handle_connect_complete_, cloud);

  iota_gcm_state_set_connection_pending(&cloud->gcm_fsm);
  return kIotaStatusSuccess;
}
