// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_PROVIDER_HTTPC_H_
#define LIBIOTA_SRC_PROVIDER_HTTPC_H_

#include "iota/provider/httpc.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Mallocs and initializes a IotaHttpClientResponse with a buffer of the
 * specified size.
 */
IotaHttpClientResponse* iota_httpc_response_create_with_size(size_t size);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_PROVIDER_HTTPC_H_
