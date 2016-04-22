// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_PROVIDER_HTTPC_H_
#define LIBIOTA_INCLUDE_IOTA_PROVIDER_HTTPC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

#include "iota/status.h"

#define IOTA_HTTP_MAX_HEADER_LENGTH 16384
#define IOTA_HTTP_MAX_DATA_LENGTH (1 << 16)

typedef struct IotaHttpClientProvider_ IotaHttpClientProvider;

/**
 * A struct for provider implementations to populate with request-specific state
 * they need to maitain during the lifetime of a request.
 */
typedef struct IotaHttpClientRequest_ IotaHttpClientRequest;

typedef enum {
  kIotaHttpMethodGet = 0,
  kIotaHttpMethodPost = 1,
  kIotaHttpMethodPut = 2,
  kIotaHttpMethodPatch = 3,
} IotaHttpMethod;

/**
 * Mallocs and initializes an IotaHttpClientRequest. The returned pointer to the
 * IotaHttpClientRequest is owned by the caller.
 *
 * Provider implementations must copy the contents of `url' and `data` to the
 * IotaHttpClientRequest.
 */
typedef IotaHttpClientRequest* (*IotaHttpClientCreateRequest)(
    const IotaHttpClientProvider* provider,
    IotaHttpMethod method,
    const char* url,
    const char* data);

/**
 * A struct for provider implemenations to populate and return in the response
 * callback, IotaHttpClientResponseCallback.
 */
typedef struct {
  uint8_t headers[IOTA_HTTP_MAX_HEADER_LENGTH];
  size_t headers_size;
  uint8_t data[IOTA_HTTP_MAX_DATA_LENGTH];
  size_t data_size;
  uint16_t status_code;
  // TODO(mcolagrosso): Add a field for response content type.
} IotaHttpClientResponse;

/**
 * A struct for provider implemenations to populate and return in the response
 * callback, IotaHttpClientResponseCallback, when there is an error in making
 * the request.
 */
typedef struct { uint16_t status_code; } IotaHttpClientError;

/**
 * Adds an HTTP header of the form
 *
 * name + ": " + value
 *
 * to the request.
 *
 * Provider implementations must copy the contents of `name` and `value` to the
 * IotaHttpClientRequest.
 *
 * Returns kIotaStatusSuccess if the provider added the header to the request.
 */
typedef IotaStatus (*IotaHttpClientAddRequestHeader)(
    const IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    const char* name,
    const char* value);

/**
 * Handles the response to an HTTP request. Clients register a callback of this
 * type with IotaHttpClientSendRequest below.
 */
typedef void (*IotaHttpClientResponseCallback)(IotaHttpClientResponse* response,
                                               IotaHttpClientError* error,
                                               void* user_data);

/**
 * Sends an HTTP request and invokes the callback with the response.
 *
 * Provider implementations must also cleans up any request state allocated in
 * IotaHttpClientCreateRequest.
 */
typedef void (*IotaHttpClientSendRequest)(
    IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    IotaHttpClientResponseCallback response_callback,
    void* user_data);

/**
 * Cleans up anything that was created with the IotaHttpClientProvider.
 */
typedef void (*IotaHttpClientDestroy)(const IotaHttpClientProvider* provider);

struct IotaHttpClientProvider_ {
  IotaHttpClientCreateRequest create_request;
  IotaHttpClientAddRequestHeader add_request_header;
  IotaHttpClientSendRequest send_request;
  IotaHttpClientDestroy destroy;
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_HTTPC_H_
