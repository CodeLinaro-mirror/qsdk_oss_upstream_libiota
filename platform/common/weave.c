// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave.h"

#include <limits.h>

#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "src/jsmn_utils.h"
#include "src/json_encoder.h"
#include "src/log.h"
#include "third_party/jsmn/jsmn.h"

static const char kRegistrationTicketsUrl[] =
    "https://www.googleapis.com/weave/v1/registrationTickets/";
static const char kFinalizeFragment[] = "/finalize";
static const char kKeyParam[] = "?key=";

static const char kOauthClientId[] = "oauthClientId";
static const char kDeviceDraft[] = "deviceDraft";

static const char kOAuthClientIdFormName[] = "client_id";
static const char kOAuthRefreshTokenFormName[] = "refresh_token";
static const char kOAuthRedirectUriFormName[] = "redirect_uri";
static const char kOAuthClientSecretFormName[] = "client_secret";
static const char kOauthGrantTypeFormName[] = "grant_type";
static const char kOauthCodeFormName[] = "code";

static const char kRedirectRobotOutOfBandValue[] = "oob";
static const char kGrantTypeAuthorizationCode[] = "authorization_code";
static const char kGrantTypeRefreshToken[] = "refresh_token";

static const char kComponents[] = "components";
static const char kState[] = "state";
static const char kTraits[] = "traits";

static const char kAccessTokenName[] = "access_token";
static const char kRefreshTokenName[] = "refresh_token";
static const char kExpiresDeltaName[] = "expires_in";

static const char kWeaveServiceUrl[] = "https://www.googleapis.com/weave/v1";
static const char kCommandsPiece[] = "commands";
static const char kQueuePiece[] = "queue";

static bool has_oauth2_settings_(const IotaSettings* settings) {
  if (settings->oauth2_api_key == NULL) {
    IOTA_LOG_ERROR("Missing oauth2 api key\n");
    return false;
  }
  if (settings->oauth2_client_id == NULL) {
    IOTA_LOG_ERROR("Missing oauth2 client id\n");
    return false;
  }
  if (settings->oauth2_client_secret == NULL) {
    IOTA_LOG_ERROR("Missing oauth2 client id\n");
    return false;
  }
  return true;
}

static bool device_draft_trait_callback_(IotaJsonObjectCallbackContext* context,
                                         const void* data) {
  const IotaDevice* device = (const IotaDevice*)data;
  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    // TODO(jmccullough): skip repeat trait definitions.
    const IotaTrait* trait = iota_device_get_trait_const(device, i);

    // TODO(rginda): Trait definition?
    IotaJsonObjectPair trait_pair = iota_json_object_pair(
        iota_trait_get_type_name(trait), iota_trait_get_schema(trait));
    if (!iota_json_object_callback_append(context, &trait_pair)) {
      return false;
    }
  }
  return true;
}

static bool device_draft_component_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  const IotaDevice* device = (const IotaDevice*)data;
  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);
    IotaJsonValue trait_names[] = {
        iota_json_string(iota_trait_get_type_name(trait))};

    IotaJsonObjectPair state_data[] = {
        iota_json_object_pair(iota_trait_get_type_name(trait),
                              iota_json_object_callback(iota_trait_encode_state,
                                                        (const void*)trait)),
    };

    IotaJsonObjectPair component_data[] = {
        iota_json_object_pair(
            kTraits, iota_json_array(trait_names, iota_json_array_count(
                                                      sizeof(trait_names)))),
        iota_json_object_pair(
            kState,
            iota_json_object_value(iota_json_object(
                state_data, iota_json_object_pair_count(sizeof(state_data))))),
    };

    IotaJsonObjectPair component_pair = iota_json_object_pair(
        iota_trait_get_name(trait),
        iota_json_object_value(iota_json_object(
            component_data,
            iota_json_object_pair_count(sizeof(component_data)))));

    if (!iota_json_object_callback_append(context, &component_pair)) {
      return false;
    }
  }
  return true;
}

static bool device_draft_callback_(IotaJsonObjectCallbackContext* context,
                                   const void* data) {
  IotaJsonObjectPair traits = iota_json_object_pair(
      kTraits, iota_json_object_callback(device_draft_trait_callback_, data));
  IotaJsonObjectPair components = iota_json_object_pair(
      kComponents,
      iota_json_object_callback(device_draft_component_callback_, data));

  // TODO(mcolagrosso): real channel behavior.
  IotaJsonObjectPair channel_data[] = {
      iota_json_object_pair("supportedType", iota_json_string("pull")),
  };

  IotaJsonObjectPair channel = iota_json_object_pair(
      "channel",
      iota_json_object_value(iota_json_object(
          channel_data, iota_json_object_pair_count(sizeof(channel_data)))));

  // TODO(jmccullough): this should come from somewhere.
  IotaJsonObjectPair modelManifestId =
      iota_json_object_pair("modelManifestId", iota_json_string("AAAAA"));

  return iota_json_object_callback_append(context, &traits) &&
         iota_json_object_callback_append(context, &components) &&
         iota_json_object_callback_append(context, &modelManifestId) &&
         iota_json_object_callback_append(context, &channel);
}

bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer) {
  if (!has_oauth2_settings_(settings)) {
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

  IotaJsonObjectPair values[] = {
      iota_json_object_pair(kOauthClientId,
                            iota_json_string(settings->oauth2_client_id)),
      iota_json_object_pair(kDeviceDraft,
                            iota_json_object_callback(device_draft_callback_,
                                                      (const void*)device)),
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
    IotaBuffer* url_buffer,
    IotaBuffer* payload_buffer) {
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

bool iota_weave_build_initial_oauth_request(const IotaSettings* settings,
                                            const IotaConstBuffer* auth_code,
                                            IotaBuffer* payload_buffer) {
  if (!has_oauth2_settings_(settings)) {
    return false;
  }

  IotaHttpFormValue values[] = {
      iota_http_form_value(kOAuthClientIdFormName, settings->oauth2_client_id),
      iota_http_form_value(kOAuthRedirectUriFormName,
                           kRedirectRobotOutOfBandValue),
      iota_http_form_value(kOAuthClientSecretFormName,
                           settings->oauth2_client_secret),
      iota_http_form_value(kOauthGrantTypeFormName,
                           kGrantTypeAuthorizationCode),
      iota_http_form_buffer_value(kOauthCodeFormName, auth_code),
  };

  return iota_http_form_encode(
      values, iota_http_form_value_count(sizeof(values)), payload_buffer);
}

bool iota_weave_get_initial_oauth_results(const IotaConstBuffer* result_json,
                                          IotaConstBuffer* access_token,
                                          int32_t* expires_in,
                                          IotaConstBuffer* refresh_token) {
  if ((result_json == NULL) || (access_token == NULL) || (expires_in == NULL) ||
      (refresh_token == NULL)) {
    return false;
  }
  // Initialize the buffer to null.
  *access_token = iota_const_buffer(NULL, 0);
  *expires_in = -1;
  *refresh_token = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!iota_status_is_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array(kAccessTokenName, access_token, kIotaFieldRequired),
      iota_field_byte_array(kRefreshTokenName, refresh_token, kIotaFieldRequired),
      iota_field_integer(kExpiresDeltaName, expires_in, kIotaFieldRequired, 0,
                         INT_MAX),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return iota_status_is_success(scan_status);
}

bool iota_weave_build_refresh_oauth_request(const IotaSettings* settings,
                                            IotaBuffer* payload_buffer) {
  if (!has_oauth2_settings_(settings)) {
    return false;
  }

  IotaHttpFormValue values[] = {
      iota_http_form_value(kOAuthRefreshTokenFormName,
                           settings->oauth2_refresh_token),
      iota_http_form_value(kOAuthClientIdFormName, settings->oauth2_client_id),
      iota_http_form_value(kOAuthClientSecretFormName,
                           settings->oauth2_client_secret),
      iota_http_form_value(kOauthGrantTypeFormName, kGrantTypeRefreshToken),
  };

  return iota_http_form_encode(
      values, iota_http_form_value_count(sizeof(values)), payload_buffer);
}

bool iota_weave_get_refresh_oauth_results(const IotaConstBuffer* result_json,
                                          IotaConstBuffer* access_token,
                                          int32_t* expires_in) {
  if ((result_json == NULL) || (access_token == NULL) || (expires_in == NULL)) {
    return false;
  }
  // Initialize default values.
  *access_token = iota_const_buffer(NULL, 0);
  *expires_in = -1;

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!iota_status_is_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array(kAccessTokenName, access_token, kIotaFieldRequired),
      iota_field_integer(kExpiresDeltaName, expires_in, kIotaFieldRequired, 0,
                         INT_MAX),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return iota_status_is_success(scan_status);
}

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

static void register_failure_(IotaWeaveCloud* cloud, IotaStatus status) {
  IotaWeaveCloudRegistrationComplete callback = cloud->registration_callback;
  if (callback != NULL) {
    callback(cloud, status, cloud->registration_data);
  }

  // Leave the callback in case they try to do this recursively.
  cloud->registration_callback = NULL;
  cloud->registration_data = NULL;

  // Actual failure.
  if (!iota_status_is_success(status)) {
    // Flush the registration settings.
    iota_settings_clear_registration(cloud->settings);
    cloud->state = kIotaWeaveCloudStateRegistrationFailed;
  }
}

static void iota_weave_cloud_advance_(IotaHttpClientResponse* response,
                                      IotaHttpClientError* error,
                                      void* user_data) {
  // TODO(jmccullough): STOPSHIP error handling/content checking.
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;
  IotaConstBuffer result_bytes =
      iota_const_buffer(response->data, response->data_size);

  uint8_t url_bytes[256] = {};
  IotaBuffer url_buf = iota_buffer(url_bytes, 0, sizeof(url_bytes));

  uint8_t payload_bytes[2048] = {};
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  switch (cloud->state) {
    case kIotaWeaveCloudStateRegistrationStarted: {
      IotaConstBuffer registration_ticket;
      if (!iota_weave_get_registration_results(&result_bytes,
                                               &registration_ticket)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        return;
      }

      if (!iota_weave_build_finalize_registration(
              cloud->settings, cloud->device, &registration_ticket, &url_buf,
              &payload_buf)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedInitResponse);
        return;
      }

      cloud->state = kIotaWeaveCloudStateRegistrationFinalizing;

      IotaHttpClientRequest* request = cloud->httpc->create_request(
          cloud->httpc, kIotaHttpMethodPost, (const char*)url_bytes,
          (const char*)payload_bytes);

      IOTA_LOG_INFO("Sending Registration Finalize Request\n");
      cloud->httpc->send_request(cloud->httpc, request,
                                 iota_weave_cloud_advance_, cloud);

      return;
    }

    case kIotaWeaveCloudStateRegistrationFinalizing: {
      IotaConstBuffer auth_code;
      IotaConstBuffer device_id;
      if (!iota_weave_get_finalize_results(&result_bytes, &auth_code,
                                           &device_id)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
        return;
      }

      IotaStatus settings_status =
          iota_settings_set_device_id(cloud->settings, &device_id);
      if (!iota_status_is_success(settings_status)) {
        register_failure_(cloud, settings_status);
        return;
      }

      if (!iota_weave_build_initial_oauth_request(cloud->settings, &auth_code,
                                                  &payload_buf)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedFinalize);
        return;
      }

      cloud->state = kIotaWeaveCloudStateRegistrationOAuth;

      IotaHttpClientRequest* request = cloud->httpc->create_request(
          cloud->httpc, kIotaHttpMethodPost,
          "https://accounts.google.com/o/oauth2/token",
          (const char*)payload_bytes);

      cloud->httpc->add_request_header(cloud->httpc, request, "Content-Type",
                                       "application/x-www-form-urlencoded");

      IOTA_LOG_INFO("Sending Registration OAuth Request\n");
      cloud->httpc->send_request(cloud->httpc, request,
                                 iota_weave_cloud_advance_, cloud);

      return;
    }

    case kIotaWeaveCloudStateRegistrationOAuth: {
      IotaConstBuffer access_token;
      int32_t expires_in;
      IotaConstBuffer refresh_token;

      if (!iota_weave_get_initial_oauth_results(&result_bytes, &access_token,
                                                &expires_in, &refresh_token)) {
        register_failure_(cloud, kIotaStatusRegistrationFailedOAuth);
        return;
      }

      IotaStatus refresh_status = iota_settings_set_oauth2_refresh_token(
          cloud->settings, &refresh_token);
      if (!iota_status_is_success(refresh_status)) {
        register_failure_(cloud, refresh_status);
      }

      time_t now = cloud->time->get(cloud->time);
      IotaStatus access_status = iota_settings_set_oauth2_access_token(
          cloud->settings, &access_token, now + expires_in);
      if (!iota_status_is_success(access_status)) {
        register_failure_(cloud, access_status);
      }

      IOTA_LOG_INFO("Registration Complete\n");
      cloud->state = kIotaWeaveCloudStateRegistrationComplete;
      cloud->oauth_state = kIotaWeaveCloudOAuthStateReady;
      // Not really a failure.
      register_failure_(cloud, kIotaStatusSuccess);
      return;
    }
    default: { return; }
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
  IotaBuffer url_buf = iota_buffer(url_bytes, 0, sizeof(url_bytes));

  uint8_t payload_bytes[2048] = {0};
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  if (!iota_weave_build_registration_ticket(cloud->settings, cloud->device,
                                            registration_token, &url_buf,
                                            &payload_buf)) {
    register_failure_(cloud, kIotaStatusRegistrationFailedInit);
    return;
  }

  cloud->state = kIotaWeaveCloudStateRegistrationStarted;

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodPatch, (const char*)url_bytes,
      (const char*)payload_bytes);

  cloud->httpc->add_request_header(cloud->httpc, request, "Content-Type",
                                   "application/json; charset=UTF-8");

  cloud->httpc->send_request(cloud->httpc, request, iota_weave_cloud_advance_,
                             cloud);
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

static IotaStatus send_get_with_oauth_(
    IotaWeaveCloud* cloud,
    const char** url_parts,
    size_t url_parts_len,
    IotaHttpFormValue* get_params,
    size_t get_param_count,
    IotaHttpClientResponseCallback callback) {
  char url_bytes[512] = {};

  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);
  for (size_t i = 0; i < url_parts_len; ++i) {
    if ((i > 0) && !iota_buffer_append_byte(&url_buf, '/')) {
      IOTA_LOG_ERROR("URL too long: %s\n", url_bytes);
      return kIotaStatusHttpUrlTooLong;
    }
    if (!iota_buffer_append(&url_buf, (const uint8_t*)url_parts[i],
                            strlen(url_parts[i]))) {
      IOTA_LOG_ERROR("URL too long: %s\n", url_bytes);
      return kIotaStatusHttpUrlTooLong;
    }
  }

  if (get_params != NULL && get_param_count > 0) {
    if (!iota_buffer_append_byte(&url_buf, '?')) {
      IOTA_LOG_ERROR("URL too long: %s\n", url_bytes);
      return kIotaStatusHttpUrlTooLong;
    }
    if (!iota_http_form_encode(get_params, get_param_count, &url_buf)) {
      IOTA_LOG_ERROR("URL too long: %s\n", url_bytes);
      return kIotaStatusHttpUrlTooLong;
    }
  }

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodGet, url_bytes, NULL);

  uint8_t auth_bytes[512] = {};
  IotaBuffer auth_header = iota_buffer(auth_bytes, 0, sizeof(auth_bytes));

  if (!iota_buffer_append(&auth_header, (const uint8_t*)"Bearer ", 7) ||
      !iota_buffer_append(&auth_header,
                          (const uint8_t*)cloud->settings->oauth2_access_token,
                          strlen(cloud->settings->oauth2_access_token))) {
    return kIotaStatusOAuthInsufficientSpace;
  }

  IotaStatus auth_header_status = cloud->httpc->add_request_header(
      cloud->httpc, request, "Authorization", (const char*)auth_bytes);

  if (!iota_status_is_success(auth_header_status)) {
    return auth_header_status;
  }

  IOTA_LOG_INFO("Sending Get Request %s\n", url_bytes);
  cloud->httpc->send_request(cloud->httpc, request, callback, cloud);
  return kIotaStatusSuccess;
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

  IotaStatus send_status = send_get_with_oauth_(
      cloud, url_parts, sizeof(url_parts) / sizeof(url_parts[0]), values,
      iota_http_form_value_count(sizeof(values)),
      iota_weave_cloud_get_command_queue_callback_);

  if (!iota_status_is_success(send_status)) {
    // TODO(jmccullough): kick into error state.
    return send_status;
  }

  return kIotaStatusSuccess;
}
