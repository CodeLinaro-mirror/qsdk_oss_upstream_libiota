// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_httpc.h"

#include <stdlib.h>
#include <string.h>

#include "iota/status.h"

typedef struct { IotaHttpClientProvider iota_provider; } MwHttpClientProvider;

struct IotaHttpClientRequest_ {
  IotaHttpClientResponse* response;
  IotaHttpClientError* error;
  void* user_data;
  IotaHttpClientResponseCallback stream_response_callback;
};

static IotaHttpClientRequest* create_request_(IotaHttpClientProvider* provider,
                                              IotaHttpMethod method,
                                              const char* url,
                                              const char* data) {
  IotaHttpClientRequest* request =
      (IotaHttpClientRequest*)malloc(sizeof(IotaHttpClientRequest));
  IotaHttpClientResponse* response =
      (IotaHttpClientResponse*)malloc(sizeof(IotaHttpClientResponse));
  *response = (IotaHttpClientResponse){};
  IotaHttpClientError* error =
      (IotaHttpClientError*)malloc(sizeof(IotaHttpClientError));
  *error = (IotaHttpClientError){};
  *request = (IotaHttpClientRequest){
      .response = response,
      .error = error,
      .user_data = NULL,
      .stream_response_callback = NULL,
  };

  return request;
}

static IotaStatus add_request_header_(const IotaHttpClientProvider* provider,
                                      IotaHttpClientRequest* request,
                                      const char* name,
                                      const char* value) {
  return kIotaStatusSuccess;
}

static IotaStatus set_stream_response_callback_(
    const IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    IotaHttpClientResponseCallback stream_response_callback) {
  request->stream_response_callback = stream_response_callback;
  return kIotaStatusSuccess;
}

static void release_request_(IotaHttpClientProvider* provider,
                             IotaHttpClientRequest* request) {
  free(request);
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {}

static void destroy_(const IotaHttpClientProvider* iota_provider) {
  MwHttpClientProvider* provider = (MwHttpClientProvider*)iota_provider;
  free(provider);
}

IotaHttpClientProvider* mw_iota_httpc_create() {
  MwHttpClientProvider* provider =
      (MwHttpClientProvider*)malloc(sizeof(MwHttpClientProvider));

  *provider = (MwHttpClientProvider){
      .iota_provider =
          (IotaHttpClientProvider){
              .create_request = &create_request_,
              .add_request_header = &add_request_header_,
              .set_stream_response_callback = &set_stream_response_callback_,
              .send_request = &send_request_,
              .release_request = &release_request_,
              .destroy = &destroy_,
          },
  };

  return (IotaHttpClientProvider*)provider;
}
