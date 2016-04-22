// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_TRAIT_DEVICE_TRAIT_H_
#define LIBIOTA_INCLUDE_IOTA_TRAIT_DEVICE_TRAIT_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct IotaDeviceTrait_ IotaDeviceTrait;

/**
 * Mallocs and initializes a device trait with the specified name.
 */
IotaDeviceTrait* iota_device_trait_create(const char* name);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_TRAIT_ONOFF_H_
