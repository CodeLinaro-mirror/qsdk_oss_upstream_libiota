// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/provider/httpc.h"

#include "iota/alloc.h"
#include "src/iota_assert.h"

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

IotaHttpClientResponse* iota_httpc_response_create() {
  IotaHttpClientResponse* response =
      (IotaHttpClientResponse*)IOTA_ALLOC(sizeof(IotaHttpClientResponse));

  *response = (IotaHttpClientResponse){};

  // Space for a trailing \0.
  response->data_buf =
      iota_buffer(response->data, 0, sizeof(response->data) - 1);

  return response;
}

void iota_httpc_response_destroy(IotaHttpClientResponse* response) {
  IOTA_FREE(response);
}
