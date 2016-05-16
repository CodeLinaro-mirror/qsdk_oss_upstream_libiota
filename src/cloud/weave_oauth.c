// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/weave_oauth.h"

#include <limits.h>

#include "iota/http_util.h"
#include "iota/json_parser.h"

static const char kOAuthClientIdFormName[] = "client_id";
static const char kOAuthRefreshTokenFormName[] = "refresh_token";
static const char kOAuthRedirectUriFormName[] = "redirect_uri";
static const char kOAuthClientSecretFormName[] = "client_secret";
static const char kOauthGrantTypeFormName[] = "grant_type";
static const char kOauthCodeFormName[] = "code";

static const char kRedirectRobotOutOfBandValue[] = "oob";
static const char kGrantTypeAuthorizationCode[] = "authorization_code";
static const char kGrantTypeRefreshToken[] = "refresh_token";

static const char kAccessTokenName[] = "access_token";
static const char kRefreshTokenName[] = "refresh_token";
static const char kExpiresDeltaName[] = "expires_in";

static const char kErrorTokenName[] = "error";
static const char kInvalidGrantValue[] = "invalid_grant";

bool iota_weave_build_initial_oauth_request(const IotaSettings* settings,
                                            const IotaConstBuffer* auth_code,
                                            IotaBuffer* payload_buffer) {
  if (!iota_settings_has_oauth2_api_keys(settings)) {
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
      iota_field_byte_array(kRefreshTokenName, refresh_token,
                            kIotaFieldRequired),
      iota_field_integer(kExpiresDeltaName, expires_in, kIotaFieldRequired, 0,
                         INT_MAX),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return iota_status_is_success(scan_status);
}

bool iota_weave_build_refresh_oauth_request(const IotaSettings* settings,
                                            IotaBuffer* payload_buffer) {
  if (!iota_settings_has_oauth2_api_keys(settings)) {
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

bool is_iota_weave_oauth_account_removed(const IotaConstBuffer* result_json) {
  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!iota_status_is_success(tokenize_status)) {
    return false;
  }

  IotaConstBuffer error_value = {};
  IotaField fields[] = {
      iota_field_byte_array(kErrorTokenName, &error_value, kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  if (!iota_status_is_success(scan_status)) {
    return false;
  }

  return iota_const_buffer_strcmp(&error_value, kInvalidGrantValue) == 0;
}
