/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LIBIOTA_PLATFORM_HOST_CURL_HTTPC_H_
#define LIBIOTA_PLATFORM_HOST_CURL_HTTPC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/httpc.h"

/**
 * Creates the curl provider. The parameter cacert_file is a filename string
 * that points to the certificate bundle to be used for SSL connections. This
 * string is copied to memory, so the caller need not maintain the pointer.
 */
IotaHttpClientProvider* curl_iota_httpc_create(const char* cacert_file);

/** Runs the curl provider with a timeout_ms timeout. */
void curl_iota_httpc_execute(IotaHttpClientProvider* provider, int timeout_ms);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_HOST_CURL_HTTPC_H_
