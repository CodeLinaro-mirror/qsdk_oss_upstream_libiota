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

#include "src/cloud/gcm.h"
#include "src/cloud/weave_encoding.h"
#include "src/cloud/weave_http.h"
#include "src/cloud/weave_oauth.h"
#include "src/cloud/weave_state_machine.h"
#include "src/device.h"
#include "src/log.h"

static const char kOauthClientId[] = "oauthClientId";
static const char kDevicesFragment[] = "devices";
static const char kClaimVerb[] = "claim";
static const char kApiKey[] = "key";
static const char kSerialNumber[] = "serialNumber";
static const char kModelManifestId[] = "modelManifestId";
static const char kInterfaceVersion[] = "interfaceVersion";
static const char kFirmwareVersion[] = "firmwareVersion";

bool iota_weave_get_claim_results_(const IotaConstBuffer* result_json,
                                   IotaConstBuffer* device_id,
                                   IotaConstBuffer* auth_code,
                                   IotaConstBuffer* gcm_registration_id) {
  // Initialize the buffers to null.
  *device_id = iota_const_buffer(NULL, 0);
  *auth_code = iota_const_buffer(NULL, 0);
  *gcm_registration_id = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!is_iota_status_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array("deviceId", device_id, kIotaFieldRequired),
      iota_field_byte_array("authorizationCode", auth_code, kIotaFieldRequired),
      iota_field_byte_array("gcmRegistrationId", gcm_registration_id,
                            kIotaFieldRequired),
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

    iota_weave_cloud_device_state_set_failure(&cloud->device_fsm, NULL);
  }
}

ssize_t claim_registration_(IotaStatus request_status,
                            IotaHttpClientResponse* response,
                            void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  IotaConstBuffer result_bytes =
      iota_const_buffer_from_buffer(&response->data_buf);

  switch (cloud->state) {
    case kIotaWeaveCloudStateRegistrationStarted: {
      IotaConstBuffer device_id;
      IotaConstBuffer auth_code;
      IotaConstBuffer gcm_registration_id;
      if (!is_iota_status_success(request_status) ||
          !iota_weave_get_claim_results_(&result_bytes, &device_id, &auth_code,
                                         &gcm_registration_id)) {
        IOTA_LOG_WARN("Registration claim failed:");
        IOTA_LOG_LINES_WARN(result_bytes);
        // TODO(borthakur): Define new registration failure enums.
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        break;
      }

      IotaStatus settings_status =
          iota_settings_set_device_id(cloud->settings, &device_id);
      if (!is_iota_status_success(settings_status)) {
        register_failure_(cloud, settings_status);
        break;
      }

      if (!iota_gcm_update_registration_id(cloud, gcm_registration_id)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        break;
      }

      cloud->state = kIotaWeaveCloudStateRegistrationOAuth;
      IOTA_LOG_INFO("Sending Registration OAuth Request");
      IotaStatus status = iota_weave_oauth_send_initial_request(
          cloud, &auth_code, claim_registration_);
      if (!is_iota_status_success(status)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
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
      iota_weave_cloud_initial_state_update_set_complete(cloud);
      cloud->oauth_state = kIotaWeaveCloudOAuthStateReady;
      // Initial update baked into the registration process.
      iota_weave_cloud_device_state_set_complete(&cloud->device_fsm, NULL);
      // Not really a failure, but forces a callback to the daemon with
      // success status.
      register_failure_(cloud, kIotaStatusSuccess);

      if (cloud->event_callback) {
        cloud->event_callback(kIotaWeaveCloudRegistrationSucceededEvent, NULL,
                              cloud->event_callback_user_data);
      }
      break;
    }
    default:
      break;
  }
  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus send_claim_request_(IotaWeaveCloud* cloud,
                               const char* registration_ticket) {
  if (!iota_settings_has_oauth2_api_keys(cloud->settings)) {
    return kIotaStatusOAuthCredentialsMissing;
  }

  IotaConstBuffer url_parts[] = {
      iota_const_buffer_from_string(IOTA_WEAVE_URL),
      iota_const_buffer_from_string(kDevicesFragment),
  };

  IotaConstBuffer claim_verb = iota_const_buffer_from_string(kClaimVerb);

  IotaHttpFormValue url_params[] = {
      iota_http_form_value(kApiKey,
                           cloud->settings->oauth2_keys.oauth2_api_key),
  };

  IotaStateVersion pending_version =
      iota_device_get_state_version(cloud->device);

  IotaWeaveEncoderContext state_context = {
      .cloud = cloud, .partial = false,
  };

  IotaJsonObjectPair device_details[] = {
      iota_json_object_pair(
          kOauthClientId,
          iota_json_string(cloud->settings->oauth2_keys.oauth2_client_id)),
      iota_json_object_pair(kSerialNumber,
                            iota_json_string(cloud->device->serial_number)),
      iota_json_object_pair(kModelManifestId,
                            iota_json_string(cloud->device->model_manifest_id)),
      iota_json_object_pair(kInterfaceVersion,
                            iota_json_string(cloud->device->interface_version)),
      iota_json_object_pair(kFirmwareVersion,
                            iota_json_string(cloud->device->firmware_version)),
      iota_json_object_pair(
          "state", iota_weave_cloud_full_device_state_value_(&state_context)),
  };

  IotaJsonObject device = iota_json_object(
      device_details, iota_json_object_pair_count(sizeof(device_details)));

  IotaJsonObjectPair values[] = {
      iota_json_object_pair("provisionId",
                            iota_json_string(registration_ticket)),
      iota_json_object_pair("device", iota_json_object_value(device)),
  };

  IotaJsonObject registration_object =
      iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

  iota_buffer_reset(&cloud->scratch_buf);
  if (!iota_json_encode_object(&registration_object, &cloud->scratch_buf)) {
    return kIotaStatusJsonSerializationFailed;
  }

  iota_weave_cloud_device_state_set_partial_sync_pending(
      &cloud->device_fsm, pending_version, cloud->providers->time);

  return iota_weave_cloud_send_without_oauth(
      kIotaHttpMethodPost, kIotaHttpContentTypeJson, cloud, url_parts,
      sizeof(url_parts) / sizeof(url_parts[0]), &claim_verb, url_params,
      iota_http_form_value_count(sizeof(url_params)), &cloud->scratch_buf,
      false, claim_registration_);
}

void iota_weave_cloud_register(IotaWeaveCloud* cloud,
                               const char* provisioned_id,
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

  IotaStatus status = send_claim_request_(cloud, provisioned_id);

  if (!is_iota_status_success(status)) {
    register_failure_(cloud, kIotaStatusRegistrationFailedInit);
    return;
  }
}
