/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "src/cloud/weave_register.h"

#include "iota/config.h"
#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "iota/settings.h"
#include "src/cloud/weave_encoding.h"
#include "src/cloud/weave_http.h"
#include "src/cloud/weave_oauth.h"
#include "src/cloud/weave_state_machine.h"
#include "src/log.h"

static const char kRegistrationTicketsFragment[] = "registrationTickets";
static const char kFinalizeFragment[] = "finalize";

static const char kOauthClientId[] = "oauthClientId";
static const char kDeviceDraft[] = "deviceDraft";

/** Declaration for the registration state machine. */
static ssize_t advance_registration_(IotaStatus request_status,
                                     IotaHttpClientResponse* response,
                                     void* user_data);

IotaStatus send_registration_request_(IotaWeaveCloud* cloud,
                                      const char* registration_ticket) {
  if (!iota_settings_has_oauth2_api_keys(cloud->settings)) {
    return kIotaStatusOAuthCredentialsMissing;
  }

  IotaConstBuffer url_parts[] = {
      iota_const_buffer_from_string(IOTA_WEAVE_URL),
      iota_const_buffer_from_string(kRegistrationTicketsFragment),
      iota_const_buffer_from_string(registration_ticket),
  };

  IotaHttpFormValue url_params[] = {
      iota_http_form_value("key", cloud->settings->oauth2_keys.oauth2_api_key),
  };

  IotaWeaveEncoderContext state_context = {.cloud = cloud};

  IotaJsonObjectPair values[] = {
      iota_json_object_pair(
          kOauthClientId,
          iota_json_string(cloud->settings->oauth2_keys.oauth2_client_id)),
      iota_json_object_pair(
          kDeviceDraft,
          iota_weave_cloud_device_definition_value_(&state_context)),
  };

  IotaJsonObject registration_object =
      iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

  iota_buffer_reset(&cloud->scratch_buf);
  if (!iota_json_encode_object(&registration_object, &cloud->scratch_buf)) {
    return kIotaStatusJsonSerializationFailed;
  }

  // Record what version we started syncing for the registration flow.
  cloud->device_fsm.pending_state_version =
      iota_device_get_state_version(cloud->device);

  return iota_weave_cloud_send_without_oauth(
      kIotaHttpMethodPatch, kIotaHttpContentTypeJson, cloud, url_parts,
      sizeof(url_parts) / sizeof(url_parts[0]), NULL, url_params,
      iota_http_form_value_count(sizeof(url_params)), &cloud->scratch_buf,
      false /* status_only */, advance_registration_);
}

bool iota_weave_get_registration_results(const IotaConstBuffer* result_json,
                                         IotaConstBuffer* registration_ticket) {
  // Initialize the buffer to null.
  *registration_ticket = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!is_iota_status_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array("id", registration_ticket, kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return is_iota_status_success(scan_status);
}

IotaStatus send_finalize_registration_(
    IotaWeaveCloud* cloud,
    const IotaConstBuffer* registration_ticket) {
  if (!iota_settings_has_oauth2_api_keys(cloud->settings)) {
    return kIotaStatusOAuthCredentialsMissing;
  }

  IotaConstBuffer url_parts[] = {
      iota_const_buffer_from_string(IOTA_WEAVE_URL),
      iota_const_buffer_from_string(kRegistrationTicketsFragment),
      *registration_ticket, iota_const_buffer_from_string(kFinalizeFragment),
  };

  IotaHttpFormValue url_params[] = {
      iota_http_form_value("key", cloud->settings->oauth2_keys.oauth2_api_key),
  };

  return iota_weave_cloud_send_without_oauth(
      kIotaHttpMethodPost, kIotaHttpContentTypeJson, cloud, url_parts,
      sizeof(url_parts) / sizeof(url_parts[0]), NULL, url_params,
      iota_http_form_value_count(sizeof(url_params)), NULL,
      false /* status_only */, advance_registration_);
}

bool iota_weave_get_finalize_results(const IotaConstBuffer* result_json,
                                     IotaConstBuffer* auth_code,
                                     IotaConstBuffer* device_id) {
  // Initialize the buffer to null.
  *auth_code = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!is_iota_status_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array("robotAccountAuthorizationCode", auth_code,
                            kIotaFieldRequired),
      iota_field_byte_array("deviceId", device_id, kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return is_iota_status_success(scan_status);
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
  if (!is_iota_status_success(status)) {
    // Flush the registration settings.
    iota_settings_clear_registration(cloud->settings);
    cloud->state = kIotaWeaveCloudStateRegistrationFailed;

    if (cloud->event_callback) {
      cloud->event_callback(kIotaWeaveCloudRegistrationFailedEvent, NULL,
                            cloud->event_callback_user_data);
    }
  }
}

ssize_t advance_registration_(IotaStatus request_status,
                              IotaHttpClientResponse* response,
                              void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  IotaConstBuffer result_bytes =
      iota_const_buffer_from_buffer(&response->data_buf);

  switch (cloud->state) {
    case kIotaWeaveCloudStateRegistrationStarted: {
      IotaConstBuffer registration_ticket;
      if (!is_iota_status_success(request_status) ||
          !iota_weave_get_registration_results(&result_bytes,
                                               &registration_ticket)) {
        IOTA_LOG_WARN("Registration Ticket Failed:");
        IOTA_LOG_LINES_WARN(result_bytes);
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        break;
      }

      // Tickle the device_fsm to note what version was synced as part of the
      // registration update to avoid changes if anything was done locally
      // before registration starts.
      cloud->device_fsm.synced_state_version =
          cloud->device_fsm.pending_state_version;

      cloud->state = kIotaWeaveCloudStateRegistrationFinalizing;
      IOTA_LOG_INFO("Sending Registration Finalize Request");
      IotaStatus status =
          send_finalize_registration_(cloud, &registration_ticket);
      if (!is_iota_status_success(status)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        break;
      }
      break;
    }

    case kIotaWeaveCloudStateRegistrationFinalizing: {
      IotaConstBuffer auth_code;
      IotaConstBuffer device_id;
      if (!is_iota_status_success(request_status) ||
          !iota_weave_get_finalize_results(&result_bytes, &auth_code,
                                           &device_id)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
        break;
      }

      IotaStatus settings_status =
          iota_settings_set_device_id(cloud->settings, &device_id);
      if (!is_iota_status_success(settings_status)) {
        register_failure_(cloud, settings_status);
        break;
      }

      cloud->state = kIotaWeaveCloudStateRegistrationOAuth;
      IOTA_LOG_INFO("Sending Registration OAuth Request");
      IotaStatus status = iota_weave_oauth_send_initial_request(
          cloud, &auth_code, advance_registration_);
      if (!is_iota_status_success(status)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
        break;
      }
      break;
    }

    case kIotaWeaveCloudStateRegistrationOAuth: {
      IotaConstBuffer access_token;
      int32_t expires_in;
      IotaConstBuffer refresh_token;

      if (!is_iota_status_success(request_status) ||
          !iota_weave_get_initial_oauth_results(&result_bytes, &access_token,
                                                &expires_in, &refresh_token)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedOAuth);
        break;
      }

      IotaStatus refresh_status = iota_settings_set_oauth2_refresh_token(
          cloud->settings, &refresh_token);
      if (!is_iota_status_success(refresh_status)) {
        register_failure_(cloud, refresh_status);
        break;
      }

      time_t now = cloud->providers->time->get(cloud->providers->time);
      IotaStatus access_status = iota_settings_set_oauth2_access_token(
          cloud->settings, &access_token, now + expires_in);
      if (!is_iota_status_success(access_status)) {
        register_failure_(cloud, access_status);
        break;
      }

      IOTA_LOG_INFO("Registration Complete");
      cloud->state = kIotaWeaveCloudStateRegistrationComplete;
      cloud->oauth_state = kIotaWeaveCloudOAuthStateReady;
      // Initial update baked into the registration process.
      iota_weave_cloud_device_state_set_complete(&cloud->device_fsm, NULL);
      // Not really a failure.
      register_failure_(cloud, kIotaStatusSuccess);

      if (cloud->event_callback) {
        cloud->event_callback(kIotaWeaveCloudRegistrationSucceededEvent, NULL,
                              cloud->event_callback_user_data);
      }
      break;
    }
    default: { break; }
  }
  return iota_buffer_get_length(&response->data_buf);
}

void iota_weave_cloud_register(IotaWeaveCloud* cloud,
                               const char* registration_ticket,
                               IotaWeaveCloudRegistrationComplete callback,
                               void* callback_data) {
  if (cloud->registration_callback != NULL || callback == NULL) {
    if (callback != NULL) {
      callback(cloud, kIotaStatusRegistrationInProgress, callback_data);
    }
    return;
  }
  if (cloud->state != kIotaWeaveCloudStateUnknown &&
      cloud->state != kIotaWeaveCloudStateRegistrationFailed) {
    if (callback != NULL) {
      callback(cloud, kIotaStatusRegistrationExists, callback_data);
    }
    return;
  }

  cloud->registration_callback = callback;
  cloud->registration_data = callback_data;

  cloud->state = kIotaWeaveCloudStateRegistrationStarted;

  IotaStatus status = send_registration_request_(cloud, registration_ticket);
  if (!is_iota_status_success(status)) {
    register_failure_(cloud, kIotaStatusRegistrationFailedInit);
    return;
  }
}
