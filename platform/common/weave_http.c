// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave_http.h"

#include "src/log.h"

IotaStatus iota_weave_cloud_send_get_with_oauth_(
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
