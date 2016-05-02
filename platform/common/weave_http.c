// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave_http.h"

#include "src/log.h"

#define URL_BUFFER_LEN 512
#define AUTH_BUFFER_LEN 512

static const char kAuthorizationHeader[] = "Authorization";
static const char kContentTypeHeader[] = "Content-Type";
static const char kJsonContentType[] = "application/json; charset=UTF-8";

static IotaStatus build_url_(const char** url_parts,
                             size_t url_parts_len,
                             IotaHttpFormValue* url_params,
                             size_t url_param_count,
                             IotaBuffer* url_buf) {
  for (size_t i = 0; i < url_parts_len; ++i) {
    if ((i > 0) && !iota_buffer_append_byte(url_buf, '/')) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
    if (!iota_buffer_append(url_buf, (const uint8_t*)url_parts[i],
                            strlen(url_parts[i]))) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
  }

  if (url_params != NULL && url_param_count > 0) {
    if (!iota_buffer_append_byte(url_buf, '?')) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
    if (!iota_http_form_encode(url_params, url_param_count, url_buf)) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
  }
  return kIotaStatusSuccess;
}

IotaStatus add_bearer_token_(IotaWeaveCloud* cloud,
                             IotaHttpClientRequest* request) {
  uint8_t auth_bytes[AUTH_BUFFER_LEN] = {};
  IotaBuffer auth_header = iota_buffer(auth_bytes, 0, sizeof(auth_bytes) - 1);

  if (!iota_buffer_append(&auth_header, (const uint8_t*)"Bearer ", 7) ||
      !iota_buffer_append(&auth_header,
                          (const uint8_t*)cloud->settings->oauth2_access_token,
                          strlen(cloud->settings->oauth2_access_token))) {
    return kIotaStatusOAuthInsufficientSpace;
  }

  IotaStatus auth_header_status = cloud->httpc->add_request_header(
      cloud->httpc, request, kAuthorizationHeader, (const char*)auth_bytes);

  if (!iota_status_is_success(auth_header_status)) {
    return auth_header_status;
  }

  return kIotaStatusSuccess;
}

IotaStatus iota_weave_cloud_send_get_with_oauth_(
    IotaWeaveCloud* cloud,
    const char** url_parts,
    size_t url_parts_len,
    IotaHttpFormValue* get_params,
    size_t get_param_count,
    IotaHttpClientResponseCallback callback) {
  char url_bytes[URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);
  IotaStatus url_status = build_url_(url_parts, url_parts_len, get_params,
                                     get_param_count, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodGet, url_bytes, NULL);

  IotaStatus bearer_status = add_bearer_token_(cloud, request);
  if (!iota_status_is_success(bearer_status)) {
    // TODO(jmccullough): destroy request on pre-send failure.
    return bearer_status;
  }

  IOTA_LOG_INFO("Sending Get Request %s\n", url_bytes);
  cloud->httpc->send_request(cloud->httpc, request, callback, cloud);
  return kIotaStatusSuccess;
}

IotaStatus iota_weave_cloud_send_patch_with_oauth_(
    IotaWeaveCloud* cloud,
    const char** url_parts,
    size_t url_parts_len,
    IotaBuffer* data,
    IotaHttpClientResponseCallback callback) {
  char url_bytes[URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);
  IotaStatus url_status =
      build_url_(url_parts, url_parts_len, NULL, 0, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  uint8_t* bytes;
  size_t bytes_length;
  size_t bytes_capacity;
  iota_buffer_get_bytes(data, &bytes, &bytes_length, &bytes_capacity);

  IotaHttpClientRequest* request = cloud->httpc->create_request(
      cloud->httpc, kIotaHttpMethodPatch, url_bytes, (const char*)bytes);

  IotaStatus bearer_status = add_bearer_token_(cloud, request);
  if (!iota_status_is_success(bearer_status)) {
    // TODO(jmccullough): destroy request on pre-send failure.
    return bearer_status;
  }
  IotaStatus type_status = cloud->httpc->add_request_header(
      cloud->httpc, request, kContentTypeHeader, kJsonContentType);
  if (!iota_status_is_success(type_status)) {
    return type_status;
  }

  IOTA_LOG_INFO("Sending Patch Request %s\n", url_bytes);
  cloud->httpc->send_request(cloud->httpc, request, callback, cloud);
  return kIotaStatusSuccess;
}
