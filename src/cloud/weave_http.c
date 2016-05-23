// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/weave_http.h"

#include "src/log.h"

#define URL_BUFFER_LEN 512
#define AUTH_BUFFER_LEN 512

static const char kAuthorizationHeader[] = "Authorization";
static const char kContentTypeHeader[] = "Content-Type";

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

  return cloud->providers->httpc->add_request_header(
      cloud->providers->httpc, request, kAuthorizationHeader,
      (const char*)auth_bytes);
}

static IotaStatus send_(IotaHttpMethod method,
                        IotaHttpContentType content_type,
                        IotaWeaveCloud* cloud,
                        IotaConstBuffer url_parts[],
                        size_t url_parts_len,
                        IotaHttpFormValue* get_params,
                        size_t get_param_count,
                        IotaBuffer* data,
                        bool use_oauth,
                        IotaHttpClientResponseCallback callback) {
  char url_bytes[URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);
  IotaStatus url_status = iota_http_build_url(
      url_parts, url_parts_len, get_params, get_param_count, &url_buf);
  if (!iota_status_is_success(url_status)) {
    return url_status;
  }

  uint8_t* bytes = NULL;
  size_t bytes_length = 0;
  size_t bytes_capacity = 0;
  if (data != NULL) {
    iota_buffer_get_bytes(data, &bytes, &bytes_length, &bytes_capacity);
  }

  // Force an empty body for non-GET methods if the parameter is NULL.
  // This helps the provider to set a content-length:0.
  if (method != kIotaHttpMethodGet && bytes == NULL) {
    bytes = (uint8_t*)"";
  }

  IotaHttpClientRequest* request = cloud->providers->httpc->create_request(
      cloud->providers->httpc, method, url_bytes, (const char*)bytes);

  if (request == NULL) {
    return kIotaStatusHttpRequestFailure;
  }

  if (use_oauth) {
    IotaStatus bearer_status = add_bearer_token_(cloud, request);
    if (!iota_status_is_success(bearer_status)) {
      cloud->providers->httpc->release_request(cloud->providers->httpc,
                                               request);
      return bearer_status;
    }
  }

  const char* content_type_str = iota_http_content_type_name(content_type);
  if (content_type_str != NULL) {
    IotaStatus type_status = cloud->providers->httpc->add_request_header(
        cloud->providers->httpc, request, kContentTypeHeader, content_type_str);
    if (!iota_status_is_success(type_status)) {
      cloud->providers->httpc->release_request(cloud->providers->httpc,
                                               request);
      return type_status;
    }
  }

  IOTA_LOG_INFO("Sending %s Request %s", iota_http_method_name(method),
                url_bytes);
  cloud->providers->httpc->send_request(cloud->providers->httpc, request,
                                        callback, cloud);
  return kIotaStatusSuccess;
}

IotaStatus iota_weave_cloud_send_without_oauth(
    IotaHttpMethod method,
    IotaHttpContentType content_type,
    IotaWeaveCloud* cloud,
    IotaConstBuffer url_parts[],
    size_t url_parts_len,
    IotaHttpFormValue* get_params,
    size_t get_param_count,
    IotaBuffer* data,
    IotaHttpClientResponseCallback callback) {
  return send_(method, content_type, cloud, url_parts, url_parts_len,
               get_params, get_param_count, data, false /* use_oauth */,
               callback);
}

IotaStatus iota_weave_cloud_send_get_with_oauth_(
    IotaWeaveCloud* cloud,
    IotaConstBuffer url_parts[],
    size_t url_parts_len,
    IotaHttpFormValue* get_params,
    size_t get_param_count,
    IotaHttpClientResponseCallback callback) {
  return send_(kIotaHttpMethodGet, kIotaHttpContentTypeNone, cloud, url_parts,
               url_parts_len, get_params, get_param_count, NULL,
               true /* use_oauth */, callback);
}

IotaStatus iota_weave_cloud_send_body_with_oauth_(
    IotaHttpMethod method,
    IotaHttpContentType content_type,
    IotaWeaveCloud* cloud,
    IotaConstBuffer url_parts[],
    size_t url_parts_len,
    IotaBuffer* data,
    IotaHttpClientResponseCallback callback) {
  return send_(method, content_type, cloud, url_parts, url_parts_len, NULL, 0,
               data, true /* use_oauth */, callback);
}
