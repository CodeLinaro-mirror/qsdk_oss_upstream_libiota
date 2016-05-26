// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/provider/httpc.h"

#include "iota/alloc.h"
#include "src/iota_assert.h"

static uint16_t global_request_id_sequence = 0;

/* Defines common provider functionality. */

const char* iota_http_method_name(IotaHttpMethod method) {
  switch (method) {
    case kIotaHttpMethodGet:
      return "GET";
    case kIotaHttpMethodPost:
      return "POST";
    case kIotaHttpMethodPut:
      return "PUT";
    case kIotaHttpMethodPatch:
      return "PATCH";
    default:
      IOTA_ASSERT(false, "Unknown http method");
      return "UNKNOWN";
  }
}

const char* iota_http_content_type_name(IotaHttpContentType content_type) {
  switch (content_type) {
    case kIotaHttpContentTypeFormUrlEncoded:
      return "application/x-www-form-urlencoded";
    case kIotaHttpContentTypeJson:
      return "application/json; charset=UTF-8";
    default:
      return NULL;
  }
}

IotaHttpClientResponse* iota_httpc_response_create() {
  return iota_httpc_response_create_with_size(IOTA_HTTP_MAX_DATA_LENGTH);
}

IotaHttpClientResponse* iota_httpc_response_create_with_size(size_t size) {
  uint8_t* buf = (uint8_t*)IOTA_ALLOC(sizeof(IotaHttpClientResponse) + size);

  IotaHttpClientResponse* response = (IotaHttpClientResponse*)buf;
  *response = (IotaHttpClientResponse){};

  uint8_t* data = buf + sizeof(IotaHttpClientResponse);

  // Space for a trailing \0.
  response->data_buf = iota_buffer(data, 0, size - 1);
  // Zero-pad the end.
  data[size - 1] = 0;

  response->request_id = ++global_request_id_sequence;

  // Zero the buffer.
  iota_buffer_reset(&response->data_buf);

  return response;
}

void iota_httpc_response_destroy(IotaHttpClientResponse* response) {
  IOTA_FREE(response);
}
