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

#include "iota/buffer.h"
#include "iota/status.h"

#define IOTA_HTTP_MAX_DATA_LENGTH 8192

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
 * Returns a descriptive string of the method enum value.
 */
const char* iota_http_method_name(IotaHttpMethod method);

typedef enum {
  kIotaHttpContentTypeNone = 0,
  kIotaHttpContentTypeJson = 1,
  kIotaHttpContentTypeFormUrlEncoded = 2,
} IotaHttpContentType;

/**
 * Returns the Content-Type associated with the content_type.
 *
 * Returns NULL on unrecognized enum or None.
 */
const char* iota_http_content_type_name(IotaHttpContentType content_type);

/**
 * Mallocs and initializes an IotaHttpClientRequest. The returned pointer to the
 * IotaHttpClientRequest is owned by the caller.
 *
 * Provider implementations must copy the contents of `url' and `data` to the
 * IotaHttpClientRequest.
 */
typedef IotaHttpClientRequest* (*IotaHttpClientCreateRequest)(
    IotaHttpClientProvider* provider,
    IotaHttpMethod method,
    const char* url,
    const char* data);

/**
 * Returns ownership of an IotaHttpClientRequest to the provider in the event
 * that send_request is not invoked.  send_request transfers pointer ownership
 * to the provider.
 */
typedef void (*IotaHttpClientReleaseRequest)(IotaHttpClientProvider* provider,
                                             IotaHttpClientRequest* request);

/**
 * A struct for provider implemenations to populate and return in the response
 * callback, IotaHttpClientResponseCallback.
 */
typedef struct {
  IotaBuffer data_buf;
  uint16_t status_code;
  // A short identifier to associate a response with the original request.
  uint16_t request_id;
  // True if the response overflowed the data_buffer, independent of the
  // status_code of the overall response.
  bool truncated;
  // TODO(mcolagrosso): Add a field for response content type.
} IotaHttpClientResponse;

/**
 * Mallocs and initializes a standard IotaHttpClientResponse.
 */
IotaHttpClientResponse* iota_httpc_response_create();

/**
 * Destroys an IotaHttpClientResponse.
 */
void iota_httpc_response_destroy(IotaHttpClientResponse* response);

/**
 * Returns whether the given IotaHttpClientResponse was successful, i.e., free
 * of errors.  Does not care if all of the content was received.
 */
static inline bool is_iota_http_success_ignore_truncation(
    const IotaHttpClientResponse* response) {
  return response->status_code >= 100 && response->status_code < 400;
}

/**
 * Returns whether the given IotaHttpClientResponse was successful, i.e., free
 * of errors.
 */
static inline bool is_iota_http_success(
    const IotaHttpClientResponse* response) {
  return is_iota_http_success_ignore_truncation(response) &&
         !response->truncated;
}

/**
 * Returns whether the given IotaHttpClientResponse contained an unauthorized
 * reponse code.
 */
static inline bool is_iota_http_auth_failure(
    const IotaHttpClientResponse* response) {
  return response->status_code == 401;
}

/**
 * Returns whether the given IotaHttpClientResponse contained an error code
 * indicating a server-size transport failure.
 */
static inline bool is_iota_is_transport_failure(
    const IotaHttpClientResponse* response) {
  return response->status_code >= 500 && response->status_code < 600;
}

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
 * This function must be called before IotaHttpClientSendRequest is called to
 * have an effect.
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
 * Returns an unique id that can be used to distinguish requests that is present
 * on the IotaHttpClientResponse as request_id.
 */
typedef uint16_t (*IotaHttpClientGetRequestId)(
    const IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request);

/**
 * Handles the response to an HTTP request. Clients register a callback of this
 * type with IotaHttpClientSendRequest below.
 *
 * The return value is the number of bytes of the response data that the client
 * processed. Normally, clients should return
 * iota_buffer_get_length(&response->&data_buf). In advanced usage, if this
 * callback is a stream callback, the client should return the number of bytes
 * that it actually processed. The provider implementation will remove those
 * bytes from the response data.
 */
typedef size_t (*IotaHttpClientResponseCallback)(
    IotaHttpClientResponse* response,
    IotaHttpClientError* error,
    void* user_data);

/**
 * Requests that the caller should receive HTTP response data immediately as it
 * is received. For example, if the provider implementation makes an HTTP
 * request and receives a response with the header "Transfer-Encoding" set to
 * "chunked", the provider implementation will call the response callback
 * repeatedly when it receives a chunk.
 *
 * When the provided response callback is invoked, it is called with the entire
 * response received so far.
 *
 * The callback should return the number of bytes that it processes. Those bytes
 * will be removed from the response->data buffer. If the callback returns 0,
 * the entire response->data buffer will be preserved. The same buffer will be
 * sent to the IotaHttpClientSendRequest callback when the request is completed.
 *
 * Note: This option is rarely used. Most users should make HTTP requests and
 * wait until the response is fully read before processing it. This is an
 * advanced feature for hanging-GET style requests that want to process a stream
 * of responses as they are sent from the server.
 *
 * This function must be called before IotaHttpClientSendRequest is called to
 * have an effect.
 */
typedef IotaStatus (*IotaHttpClientSetStreamResponseCallback)(
    const IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    IotaHttpClientResponseCallback stream_response_callback);

/**
 * Sends an HTTP request and invokes the callback with the response.
 *
 * The `response_callback' may be set to NULL to ignore the response. This is
 * usually a bad idea, but may be acceptable if the caller is already receiving
 * the response via the stream.
 *
 * Provider implementations must also clean up any request state allocated in
 * IotaHttpClientCreateRequest.
 */
typedef void (*IotaHttpClientSendRequest)(
    IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    IotaHttpClientResponseCallback response_callback,
    void* user_data);

/**
 * Informs the client provider that the connection state has changed.
 *
 * May be used to trigger forced timeouts.
 */
typedef void (*IotaHttpClientSetConnected)(IotaHttpClientProvider* provider,
                                           bool is_connected);

/**
 * Cleans up anything that was created with the IotaHttpClientProvider.
 */
typedef void (*IotaHttpClientDestroy)(IotaHttpClientProvider* provider);

struct IotaHttpClientProvider_ {
  IotaHttpClientCreateRequest create_request;
  IotaHttpClientAddRequestHeader add_request_header;
  IotaHttpClientGetRequestId get_request_id;
  IotaHttpClientSetStreamResponseCallback set_stream_response_callback;
  IotaHttpClientSendRequest send_request;
  IotaHttpClientReleaseRequest release_request;
  IotaHttpClientSetConnected set_connected;
  IotaHttpClientDestroy destroy;
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_HTTPC_H_
