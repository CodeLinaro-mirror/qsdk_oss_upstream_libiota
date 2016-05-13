// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/gcm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "iota/cloud/weave.h"
#include "iota/const_buffer.h"
#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "iota/provider/httpc.h"
#include "iota/settings.h"
#include "src/cloud/gcm_state_machine.h"
#include "src/cloud/weave_state_machine.h"
#include "src/log.h"

#define GCM_URL_BUFFER_LEN 512

// TODO(mcolagrosso): STOPSHIP change URLs to prod versions when ready.
static const char kGcmRootUrl[] = "https://fcm.googleapis.com";
static const char kGcmStagingPath[] = "staging/fcm/connect";
static const char kGcmRegisterPath[] = "subscribe";
static const char kGcmConnectPath[] = "bind";
static const char kGcmAckPath[] = "ack";

// The GCM field name for authorized entities in the register request.
static const char kGcmAuthorizedEntityName[] = "authorizedEntity";

// The GCM field name for the GCM registration ID in the registration response
// and the ack request.
static const char kGcmTokenName[] = "token";

// The GCM field name for the message ID in the ack request.
static const char kGcmMessageIdName[] = "message_id";

typedef enum {
  kIotaGcmPayloadTypeUnknown = 0,
  // GCM periodically sends empty payloads to keep the connection alive.
  kIotaGcmPayloadTypeEmpty = 1,
  // Before GCM stops sending messages, it sends one with a CONNECTION_DRAINING
  // payload that signifies that the device should reconnect.
  kIotaGcmPayloadTypeConnectionDraining = 2,
  // This is a message from the Weave server, e.g., a COMMAND_CREATED message.
  // The GCM payload has "key":"notification" in the "data" section, and the
  // corresponding value is the actual notification.
  kIotaGcmPayloadTypeWeaveNotification = 3,
} IotaGcmPayloadType;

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
      iota_field_byte_array(kGcmTokenName, gcm_registration_id,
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
    IOTA_LOG_ERROR("Error regisitering with GCM: status_code=%d response=%s",
                   response->status_code,
                   iota_buffer_str_ptr(&response->data_buf));
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff,
                                        cloud->providers->time);
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaConstBuffer result_bytes =
      iota_const_buffer_from_buffer(&response->data_buf);

  IotaConstBuffer gcm_registration_id;
  if (!iota_gcm_get_gcm_registration_id_(&result_bytes, &gcm_registration_id)) {
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff,
                                        cloud->providers->time);
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaStatus settings_status = iota_settings_set_gcm_registration_id(
      cloud->settings, &gcm_registration_id);

  if (!iota_status_is_success(settings_status)) {
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff,
                                        cloud->providers->time);
    return iota_buffer_get_length(&response->data_buf);
  }

  iota_http_backoff_state_set_success(&cloud->gcm_backoff);
  iota_gcm_state_set_disconnected(&cloud->gcm_fsm);
  IOTA_LOG_INFO("Registering with GCM succeeded");

  iota_weave_cloud_device_set_channel_type(cloud,
                                           kIotaWeaveCloudDeviceChannelTypeGcm);

  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus iota_gcm_register(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Registering with GCM");

  char url_bytes[GCM_URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);

  const char* url_parts[] = {kGcmRootUrl, kGcmStagingPath, kGcmRegisterPath};

  IotaStatus url_status =
      iota_http_build_url(url_parts, sizeof(url_parts) / sizeof(url_parts[0]),
                          NULL /* url_params */, 0, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  IotaHttpFormValue values[] = {
      iota_http_form_value(kGcmAuthorizedEntityName, kGcmSenderId),
  };

  uint8_t payload_bytes[256] = {};
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  if (!iota_http_form_encode(values, iota_http_form_value_count(sizeof(values)),
                             &payload_buf)) {
    IOTA_LOG_ERROR(
        "GCM register: Failed to encode registration request for authorized "
        "entity: %s",
        kGcmSenderId);
    return kIotaStatusGcmRegistrationRequestCreationFailed;
  }

  IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
      cloud->providers->httpc, kIotaHttpMethodPost, url_bytes,
      (const char*)payload_bytes);
  if (request == NULL) {
    return kIotaStatusHttpRequestFailure;
  }

  iota_gcm_state_set_registration_pending(&cloud->gcm_fsm);
  cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                        iota_gcm_handle_register_, cloud);

  return kIotaStatusSuccess;
}

static IotaConstBuffer iota_gcm_get_message_id_(IotaJsonContext* json_context) {
  IotaConstBuffer message_id_buf = {};
  IotaField fields[] = {
      iota_field_byte_array(kGcmMessageIdName, &message_id_buf,
                            kIotaFieldOptional),
  };
  IotaStatus scan_status =
      iota_scan_json(json_context, fields, iota_field_count(sizeof(fields)), 0);
  if (!iota_status_is_success(scan_status)) {
    IOTA_LOG_ERROR(
        "GCM connect: Failed to find message ID in JSON object in %s",
        json_context->json.bytes);
    return iota_const_buffer(NULL, 0);
  }
  return message_id_buf;
}

static size_t iota_gcm_handle_ack_complete_(IotaHttpClientResponse* response,
                                            IotaHttpClientError* error,
                                            void* user_data) {
  IOTA_LOG_DEBUG("GCM ack: Ack response status code: %d",
                 response->status_code);
  return iota_buffer_get_length(&response->data_buf);
}

static void iota_gcm_ack_message_(IotaConstBuffer* gcm_message_id,
                                  IotaWeaveCloud* cloud) {
  char url_bytes[GCM_URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);

  const char* url_parts[] = {kGcmRootUrl, kGcmStagingPath, kGcmAckPath};

  IotaStatus url_status =
      iota_http_build_url(url_parts, sizeof(url_parts) / sizeof(url_parts[0]),
                          NULL /* url_params */, 0, &url_buf);
  if (!iota_status_is_success(url_status)) {
    IOTA_LOG_ERROR("GCM ack: Failed to build ack URL from %s %s", url_parts[0],
                   url_parts[1]);
    return;
  }

  IotaHttpFormValue values[] = {
      iota_http_form_buffer_value(kGcmMessageIdName, gcm_message_id),
      iota_http_form_value(kGcmTokenName, cloud->settings->gcm_registration_id),
  };

  uint8_t payload_bytes[256] = {};
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  if (!iota_http_form_encode(values, iota_http_form_value_count(sizeof(values)),
                             &payload_buf)) {
    IOTA_LOG_ERROR(
        "GCM register: Failed to encode ack request for message_id %s and "
        "gcm_registration_id %s",
        gcm_message_id->bytes, cloud->settings->gcm_registration_id);
    return;
  }

  IOTA_LOG_DEBUG(
      "Sending GCM ack request to url: %s with payload bytes: %s",
      url_bytes, payload_bytes);
  IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
      cloud->providers->httpc, kIotaHttpMethodPost, url_bytes,
      (const char*)payload_bytes);
  cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                        iota_gcm_handle_ack_complete_, cloud);
}

static IotaGcmPayloadType iota_gcm_determine_payload_type_(
    IotaJsonContext* json_context) {
  // Check for an empty GCM payload, i.e., {}
  // {"message_type":"control","control_type":"CONNECTION_DRAINING"}
  if (iota_const_buffer_strcmp(&json_context->json, "{}") == 0) {
    return kIotaGcmPayloadTypeEmpty;
  }

  // Scan for a GCM control message, which looks like:
  // {"message_type":"control","control_type":"CONNECTION_DRAINING"}
  IotaConstBuffer control_type_buf = {};
  IotaConstBuffer message_type_buf = {};
  IotaField control_fields[] = {
      iota_field_byte_array("message_type", &message_type_buf,
                            kIotaFieldOptional),
      iota_field_byte_array("control_type", &control_type_buf,
                            kIotaFieldOptional),
  };
  IotaStatus scan_status =
      iota_scan_json(json_context, control_fields,
                     iota_field_count(sizeof(control_fields)), 0);
  if (!iota_status_is_success(scan_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to scan JSON object in %s",
                   json_context->json.bytes);
    return kIotaGcmPayloadTypeUnknown;
  }
  if (iota_const_buffer_strcmp(&message_type_buf, "control") == 0 &&
      iota_const_buffer_strcmp(&control_type_buf, "CONNECTION_DRAINING") == 0) {
    return kIotaGcmPayloadTypeConnectionDraining;
  }

  IotaConstBuffer data_buf = iota_const_buffer(NULL, 0);
  IotaField data_fields[] = {
      iota_field_byte_array("data", &data_buf, kIotaFieldOptional),
  };

  scan_status = iota_scan_json(json_context, data_fields,
                               iota_field_count(sizeof(data_fields)), 0);
  if (!iota_status_is_success(scan_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to scan JSON object in %s",
                   json_context->json.bytes);
    return kIotaGcmPayloadTypeUnknown;
  }

  if (!iota_const_buffer_is_null(&data_buf)) {
    // TODO(mcolagrosso): For now, a GCM message with a "data" field is
    // sufficient to discern that it is a Weave notification. In the future, we
    // could look at the array value and check for the presense of a
    // "key":"notification" field in the first object of the array.
    return kIotaGcmPayloadTypeWeaveNotification;
  }

  return kIotaGcmPayloadTypeUnknown;
}

static IotaConstBuffer iota_gcm_extract_payload_(IotaBuffer* response_data) {
  // GCM messages are of the form <integer length><newline><payload body>.
  char* gcm_payload_length_token = strtok((char*)response_data->bytes, "\n");
  if (gcm_payload_length_token == NULL) {
    IOTA_LOG_ERROR("GCM connect: Failed to parse response data length: %s",
                   response_data->bytes);
    return iota_const_buffer(NULL, 0);
  }

  int gcm_payload_length = atoi(gcm_payload_length_token);
  if (gcm_payload_length <= 0) {
    IOTA_LOG_ERROR(
        "GCM connect: Failed to parse response data length: %d from token: "
        "%s",
        gcm_payload_length, gcm_payload_length_token);
    return iota_const_buffer(NULL, 0);
  }

  if (gcm_payload_length >= response_data->length) {
    IOTA_LOG_ERROR(
        "GCM connect: Claimed message payload size %d too big for its buffer "
        "size %d.",
        gcm_payload_length, (int)response_data->length);
    return iota_const_buffer(NULL, 0);
  }

  char* gcm_payload_body_token = strtok(NULL, "");
  if (gcm_payload_body_token == NULL) {
    IOTA_LOG_ERROR("GCM connect: Expected %d-byte payload but got NULL.",
                   gcm_payload_length);
    return iota_const_buffer(NULL, 0);
  }

  if (strnlen(gcm_payload_body_token, response_data->length) ==
      response_data->length) {
    IOTA_LOG_ERROR(
        "GCM connect: Actual message payload size is too big. Size is at least "
        "%d. Expected only %d.",
        (int)response_data->length, gcm_payload_length);
    return iota_const_buffer(NULL, 0);
  }

  return iota_const_buffer((const uint8_t*)gcm_payload_body_token,
                           gcm_payload_length);
}

static IotaConstBuffer iota_gcm_extract_json_object_(IotaConstBuffer* payload) {
  // The GCM payload format is [[<integer counter>,[<actual JSON object>]]]. For
  // example, the first (empty) message GCM sends is [[0,[{}]]]. We are
  // interested in only the actual JSON object. The nested arrays and integer
  // counter are not relevant.
  char* json_object_start = strchr((const char*)payload->bytes, '{');
  if (json_object_start == NULL) {
    IOTA_LOG_ERROR("GCM connect: Failed to find start of JSON object in %s",
                   payload->bytes);
    return iota_const_buffer(NULL, 0);
  }

  char* json_object_end = strrchr((const char*)payload->bytes, '}');
  if (json_object_end == NULL) {
    IOTA_LOG_ERROR("GCM connect: Failed to find end of JSON object in %s",
                   payload->bytes);
    return iota_const_buffer(NULL, 0);
  }

  size_t json_object_length = json_object_end - json_object_start + 1;

  return iota_const_buffer_slice(
      payload, json_object_start - (const char*)payload->bytes,
      json_object_length);
}

static size_t iota_gcm_handle_connect_stream_(IotaHttpClientResponse* response,
                                              IotaHttpClientError* error,
                                              void* user_data) {
  IotaConstBuffer gcm_payload = iota_gcm_extract_payload_(&response->data_buf);

  if (gcm_payload.length == 0) {
    IOTA_LOG_ERROR("GCM connect: Failed to extract payload. Ignoring message.");
    return iota_buffer_get_length(&response->data_buf);
  }

  IOTA_LOG_DEBUG("GCM connect: Received %d-byte payload: %s",
                 (int)gcm_payload.length, gcm_payload.bytes);

  IotaConstBuffer gcm_json_object = iota_gcm_extract_json_object_(&gcm_payload);

  IotaJsonContext json_context;
  IotaStatus tokenize_status =
      iota_tokenize_json(&json_context, &gcm_json_object);
  if (!iota_status_is_success(tokenize_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to tokenize JSON object in %s",
                   gcm_json_object.bytes);
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  IotaGcmPayloadType gcm_payload_type =
      iota_gcm_determine_payload_type_(&json_context);
  switch (gcm_payload_type) {
    case kIotaGcmPayloadTypeUnknown: {
      IOTA_LOG_ERROR("GCM connect: Could not determing payload type for %s.",
                     gcm_payload.bytes);
      break;
    }
    case kIotaGcmPayloadTypeEmpty: {
      // No-op. GCM periodically sends empty payloads to keep the connection
      // alive.
      IOTA_LOG_DEBUG("GCM connect: Ignoring empty GCM payload.");
      break;
    }
    case kIotaGcmPayloadTypeConnectionDraining: {
      // When GCM sends a CONNECTION_DRAINING payload
      IOTA_LOG_DEBUG("GCM connect: Got CONNECTION_DRAINING message.");
      iota_gcm_state_set_connection_draining(&cloud->gcm_fsm);
      break;
    }
    case kIotaGcmPayloadTypeWeaveNotification: {
      IotaConstBuffer gcm_message_id_buffer =
          iota_gcm_get_message_id_(&json_context);
      iota_gcm_ack_message_(&gcm_message_id_buffer, cloud);

      // TODO(mcolagrosso): Parse the notification value, which is an escaped
      // JSON string, and if it is "type":"COMMAND_CREATED", dispatch the
      // command object. Remove the line below once we parse the notification
      // value. The line below is a hack to poll the command queue on the
      // server. This will be fixed very soon in b/28789070.
      cloud->command_queue->pending_commands = true;
      break;
    }
  }

  return iota_buffer_get_length(&response->data_buf);
}

static size_t iota_gcm_handle_connect_complete_(
    IotaHttpClientResponse* response,
    IotaHttpClientError* error,
    void* user_data) {
  IOTA_LOG_DEBUG("GCM connect: Reponse completed with status code: %d",
                 response->status_code);

  if (!is_iota_http_success(response)) {
    IOTA_LOG_ERROR("GCM connect error: status_code=%d response=%s",
                   response->status_code,
                   iota_buffer_str_ptr(&response->data_buf));
    IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
    iota_http_backoff_state_add_failure(&cloud->gcm_backoff,
                                        cloud->providers->time);
  }

  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus iota_gcm_connect(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Connecting to GCM");

  IotaHttpFormValue registration_value =
      iota_http_form_value(kGcmTokenName, cloud->settings->gcm_registration_id);

  char url_bytes[GCM_URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);

  const char* url_parts[] = {kGcmRootUrl, kGcmStagingPath, kGcmConnectPath};

  IotaStatus url_status =
      iota_http_build_url(url_parts, sizeof(url_parts) / sizeof(url_parts[0]),
                          &registration_value, 1, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  IOTA_LOG_INFO("Sending GCM connect request to url: %s", url_bytes);
  IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
      cloud->providers->httpc, kIotaHttpMethodGet, url_bytes,
      NULL /* payload */);
  if (request == NULL) {
    return kIotaStatusHttpRequestFailure;
  }
  cloud->providers->httpc->set_stream_response_callback(
      cloud->providers->httpc, request, iota_gcm_handle_connect_stream_);

  iota_gcm_state_set_connection_pending(&cloud->gcm_fsm);
  cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                        iota_gcm_handle_connect_complete_,
                                        cloud);

  return kIotaStatusSuccess;
}
