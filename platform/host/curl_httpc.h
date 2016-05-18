// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_HOST_CURL_HTTPC_H_
#define LIBIOTA_PLATFORM_HOST_CURL_HTTPC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/httpc.h"

IotaHttpClientProvider* curl_iota_httpc_create();

/** Runs the curl provider with a timeout_ms timeout. */
void curl_iota_httpc_execute(IotaHttpClientProvider* provider, int timeout_ms);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_HOST_CURL_HTTPC_H_
