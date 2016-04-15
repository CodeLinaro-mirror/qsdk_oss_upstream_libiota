// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "examples/host/provider/curl_httpc.h"

#include <stdlib.h>
#include <curl/curl.h>

typedef struct { IotaHttpClientProvider iota_provider; } CurlHttpClientProvider;

struct IotaHttpClientConnection_ {
  CURL* curl;
};

static void destroy_(IotaHttpClientProvider* iota_network) {
  CurlHttpClientProvider* network = (CurlHttpClientProvider*)iota_network;
  free(network);
}

static IotaHttpClientConnection* create_https_connection_(
    IotaHttpClientProvider* network,
    const char* url,
    IotaHttpMethod method,
    const char* data) {
  IotaHttpClientConnection* connection =
      (IotaHttpClientConnection*)malloc(sizeof(IotaHttpClientConnection));
  *connection = (IotaHttpClientConnection){
      .curl = curl_easy_init(),
  };
  return connection;
}

static void destroy_https_connection_(IotaHttpClientProvider* network,
                                      IotaHttpClientConnection* connection) {
  curl_easy_cleanup(connection->curl);
  free(connection);
}

IotaHttpClientProvider* curl_iota_httpc_create() {
  CurlHttpClientProvider* provider =
      (CurlHttpClientProvider*)malloc(sizeof(CurlHttpClientProvider));

  *provider = (CurlHttpClientProvider){
      .iota_provider =
          (IotaHttpClientProvider){
              .connect = &create_https_connection_,
              .destroy_connection = &destroy_https_connection_,
              .destroy = &destroy_,
          },
  };

  curl_global_init(CURL_GLOBAL_ALL);

  return (IotaHttpClientProvider*)provider;
}
