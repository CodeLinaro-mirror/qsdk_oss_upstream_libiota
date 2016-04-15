// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_PROVIDER_HTTPC_H_
#define LIBIOTA_INCLUDE_IOTA_PROVIDER_HTTPC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef enum {
  kIotaConnectionStateDisconnected = 0,
  kIotaConnectionStateConnected = 1,
  kIotaConnectionStateFailed = 2,
} IotaConnectionState;

typedef struct IotaHttpClientProvider_ IotaHttpClientProvider;

typedef struct IotaHttpClientConnection_ IotaHttpClientConnection;

typedef enum {
  kIotaHttpMethodGet = 0,
  kIotaHttpMethodPut = 1,
  kIotaHttpMethodPost = 2,
  kIotaHttpMethodPatch = 3,
} IotaHttpMethod;

typedef IotaHttpClientConnection* (*IotaHttpClientConnect)(
    IotaHttpClientProvider* network,
    const char* url,
    IotaHttpMethod method,
    const char* data);

typedef void (*IotaHttpClientDestroyConnection)(IotaHttpClientProvider* client,
                                                IotaHttpClientConnection*);

typedef void (*IotaHttpClientDestroy)(struct IotaHttpClientProvider_*);

struct IotaHttpClientProvider_ {
  IotaHttpClientConnect connect;
  IotaHttpClientDestroyConnection destroy_connection;
  IotaHttpClientDestroy destroy;
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_NETWORK_H_
