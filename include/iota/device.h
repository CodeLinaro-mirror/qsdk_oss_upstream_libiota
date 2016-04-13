// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_DEVICE_H_
#define LIBIOTA_INCLUDE_IOTA_DEVICE_H_

#include "iota/provider/httpc.h"

typedef struct IotaDevice_ IotaDevice;

typedef struct {
  IotaHttpClientProvider* httpc;
} IotaProviders;

IotaDevice* iota_device_create(IotaProviders providers);
void iota_device_destroy(IotaDevice* device);

#endif  // LIBIOTA_INCLUDE_IOTA_DEVICE_H_
