// Copyright 2016 The Weave Authors. All rights reserved.

// found in the LICENSE file.

#include "src/cloud/weave_register.h"

#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "iota/settings.h"
#include "src/cloud/weave_oauth.h"
#include "src/cloud/weave_encoding.h"
#include "src/cloud/weave_state_machine.h"
#include "src/log.h"

static const char kRegistrationTicketsUrl[] =
    "https://www.googleapis.com/weave/v1/registrationTickets/";
static const char kFinalizeFragment[] = "/finalize";
static const char kKeyParam[] = "?key=";

static const char kOauthClientId[] = "oauthClientId";
static const char kDeviceDraft[] = "deviceDraft";

bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer) {
  if (!iota_settings_has_oauth2_api_keys(settings)) {
    return false;
  }
  if (!iota_buffer_append(url_buffer, (const uint8_t*)kRegistrationTicketsUrl,
                          strlen(kRegistrationTicketsUrl)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)registration_ticket,
                          strlen(registration_ticket)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)kKeyParam,
                          strlen(kKeyParam)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)settings->oauth2_api_key,
                          strlen(settings->oauth2_api_key))) {
    return false;
  }

  IotaWeaveEncoderContext state_context = {.device = device};

  IotaJsonObjectPair values[] = {
      iota_json_object_pair(kOauthClientId,
                            iota_json_string(settings->oauth2_client_id)),
      iota_json_object_pair(
          kDeviceDraft,
          iota_weave_cloud_device_definition_value_(&state_context)),
  };

  IotaJsonObject registration_object =
      iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

  return iota_json_encode_object(&registration_object, payload_buffer);
}

bool iota_weave_get_registration_results(const IotaConstBuffer* result_json,
                                         IotaConstBuffer* registration_ticket) {
  if ((result_json == NULL) || (registration_ticket == NULL)) {
    return false;
  }
  // Initialize the buffer to null.
  *registration_ticket = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!iota_status_is_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array("id", registration_ticket, kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return iota_status_is_success(scan_status);
}

bool iota_weave_build_finalize_registration(
    const IotaSettings* settings,
    const IotaDevice* device,
    const IotaConstBuffer* registration_ticket,
    IotaBuffer* url_buffer) {
  if (url_buffer == NULL || iota_buffer_is_null(url_buffer)) {
    return false;
  }
  const uint8_t* ticket;
  size_t ticket_len;
  iota_const_buffer_get_bytes(registration_ticket, &ticket, &ticket_len);

  if (!iota_buffer_append(url_buffer, (const uint8_t*)kRegistrationTicketsUrl,
                          strlen(kRegistrationTicketsUrl)) ||
      !iota_buffer_append(url_buffer, ticket, ticket_len) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)kFinalizeFragment,
                          strlen(kFinalizeFragment)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)kKeyParam,
                          strlen(kKeyParam)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)settings->oauth2_api_key,
                          strlen(settings->oauth2_api_key))) {
    return false;
  }
  return true;
}

bool iota_weave_get_finalize_results(const IotaConstBuffer* result_json,
                                     IotaConstBuffer* auth_code,
                                     IotaConstBuffer* device_id) {
  if (auth_code == NULL) {
    return false;
  }
  // Initialize the buffer to null.
  *auth_code = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!iota_status_is_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array("robotAccountAuthorizationCode", auth_code,
                            kIotaFieldRequired),
      iota_field_byte_array("deviceId", device_id, kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return iota_status_is_success(scan_status);
}

static void register_failure_(IotaWeaveCloud* cloud, IotaStatus status) {
  IotaWeaveCloudRegistrationComplete callback = cloud->registration_callback;
  if (callback != NULL) {
    callback(cloud, status, cloud->registration_data);
  }

  // The callbacks are left in place during the above execution so that attempts
  // to invoke register from the callback fail immediately in the register call.
  cloud->registration_callback = NULL;
  cloud->registration_data = NULL;

  // Actual failure.
  if (!iota_status_is_success(status)) {
    // Flush the registration settings.
    iota_settings_clear_registration(cloud->settings);
    cloud->state = kIotaWeaveCloudStateRegistrationFailed;
  }
}

static size_t advance_registration_(IotaHttpClientResponse* response,
                                    IotaHttpClientError* error,
                                    void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  IotaConstBuffer result_bytes =
      iota_const_buffer_from_buffer(&response->data_buf);

  uint8_t url_bytes[256] = {};
  IotaBuffer url_buf = iota_buffer(url_bytes, 0, sizeof(url_bytes));

  uint8_t payload_bytes[2048] = {};
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  switch (cloud->state) {
    case kIotaWeaveCloudStateRegistrationStarted: {
      IotaConstBuffer registration_ticket;
      if (!iota_weave_get_registration_results(&result_bytes,
                                               &registration_ticket)) {
        IOTA_LOG_WARN("Registration Ticket Failed: %s\n", response->data);
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        return iota_buffer_get_length(&response->data_buf);
      }

      if (!iota_weave_build_finalize_registration(
              cloud->settings, cloud->device, &registration_ticket, &url_buf)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        return iota_buffer_get_length(&response->data_buf);
      }

      cloud->state = kIotaWeaveCloudStateRegistrationFinalizing;

      IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
          cloud->providers->httpc, kIotaHttpMethodPost, (const char*)url_bytes,
          (const char*)payload_bytes);
      if (request == NULL) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
      }

      IOTA_LOG_INFO("Sending Registration Finalize Request\n");
      cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                            advance_registration_, cloud);

      return iota_buffer_get_length(&response->data_buf);
    }

    case kIotaWeaveCloudStateRegistrationFinalizing: {
      IotaConstBuffer auth_code;
      IotaConstBuffer device_id;
      if (!iota_weave_get_finalize_results(&result_bytes, &auth_code,
                                           &device_id)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
        return iota_buffer_get_length(&response->data_buf);
      }

      IotaStatus settings_status =
          iota_settings_set_device_id(cloud->settings, &device_id);
      if (!iota_status_is_success(settings_status)) {
        register_failure_(cloud, settings_status);
        return iota_buffer_get_length(&response->data_buf);
      }

      if (!iota_weave_build_initial_oauth_request(cloud->settings, &auth_code,
                                                  &payload_buf)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
        return iota_buffer_get_length(&response->data_buf);
      }

      cloud->state = kIotaWeaveCloudStateRegistrationOAuth;

      IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
          cloud->providers->httpc, kIotaHttpMethodPost,
          "https://accounts.google.com/o/oauth2/token",
          (const char*)payload_bytes);
      if (request == NULL) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
      }

      cloud->providers->httpc->add_request_header(
          cloud->providers->httpc, request, "Content-Type",
          "application/x-www-form-urlencoded");

      IOTA_LOG_INFO("Sending Registration OAuth Request\n");
      cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                            advance_registration_, cloud);

      return iota_buffer_get_length(&response->data_buf);
    }

    case kIotaWeaveCloudStateRegistrationOAuth: {
      IotaConstBuffer access_token;
      int32_t expires_in;
      IotaConstBuffer refresh_token;

      if (!iota_weave_get_initial_oauth_results(&result_bytes, &access_token,
                                                &expires_in, &refresh_token)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedOAuth);
        return iota_buffer_get_length(&response->data_buf);
      }

      IotaStatus refresh_status = iota_settings_set_oauth2_refresh_token(
          cloud->settings, &refresh_token);
      if (!iota_status_is_success(refresh_status)) {
        register_failure_(cloud, refresh_status);
      }

      time_t now = cloud->providers->time->get(cloud->providers->time);
      IotaStatus access_status = iota_settings_set_oauth2_access_token(
          cloud->settings, &access_token, now + expires_in);
      if (!iota_status_is_success(access_status)) {
        register_failure_(cloud, access_status);
      }

      IOTA_LOG_INFO("Registration Complete\n");
      cloud->state = kIotaWeaveCloudStateRegistrationComplete;
      cloud->oauth_state = kIotaWeaveCloudOAuthStateReady;
      // Initial update baked into the registration process.
      iota_weave_cloud_device_state_set_complete(&cloud->device_fsm);
      // Not really a failure.
      register_failure_(cloud, kIotaStatusSuccess);
      return iota_buffer_get_length(&response->data_buf);
    }
    default: { return iota_buffer_get_length(&response->data_buf); }
  }
}

void iota_weave_cloud_register(IotaWeaveCloud* cloud,
                               const char* registration_token,
                               IotaWeaveCloudRegistrationComplete callback,
                               void* callback_data) {
  if (cloud->state != kIotaWeaveCloudStateUnknown) {
    if (callback != NULL) {
      callback(cloud, kIotaStatusRegistrationExists, callback_data);
    }
    return;
  }
  if (cloud->registration_callback != NULL || callback == NULL) {
    if (callback != NULL) {
      callback(cloud, kIotaStatusRegistrationInProgress, callback_data);
    }
    return;
  }

  cloud->registration_callback = callback;
  cloud->registration_data = callback_data;

  uint8_t url_bytes[256] = {0};
  IotaBuffer url_buf = iota_buffer(url_bytes, 0, sizeof(url_bytes) - 1);

  uint8_t payload_bytes[2048] = {0};
  IotaBuffer payload_buf =
      iota_buffer(payload_bytes, 0, sizeof(payload_bytes) - 1);

  if (!iota_weave_build_registration_ticket(cloud->settings, cloud->device,
                                            registration_token, &url_buf,
                                            &payload_buf)) {
    register_failure_(cloud, kIotaStatusRegistrationFailedInit);
    return;
  }

  cloud->state = kIotaWeaveCloudStateRegistrationStarted;

  IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
      cloud->providers->httpc, kIotaHttpMethodPatch, (const char*)url_bytes,
      (const char*)payload_bytes);

  if (request == NULL) {
    IOTA_LOG_ERROR("Failed to create registration request\n");
    register_failure_(cloud, kIotaStatusRegistrationFailedInit);
    return;
  }

  cloud->providers->httpc->add_request_header(
      cloud->providers->httpc, request, "Content-Type",
      "application/json; charset=UTF-8");

  cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                        advance_registration_, cloud);
}
