// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_PROVIDER_PROVIDERS_H_
#define LIBIOTA_INCLUDE_IOTA_PROVIDER_PROVIDERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/httpc.h"
#include "iota/provider/storage.h"
#include "iota/provider/time.h"

/** A common holder for the set of providers. */
typedef struct {
  IotaTimeProvider* time;
  IotaStorageProvider* storage;
  IotaHttpClientProvider* httpc;
} IotaProviders;

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_PROVIDERS_H_
