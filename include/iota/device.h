// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_DEVICE_H_
#define LIBIOTA_INCLUDE_IOTA_DEVICE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

#include "iota/trait/trait.h"

typedef struct IotaDevice_ IotaDevice;

/**
 * Mallocs and initializes an IotaDevice.
 *
 * Copies the traits array and takes ownership of the contained traits.  The
 * traits will be valid until iota_device_destroy.
 *
 * Caller maintains ownership of the traits array.
 */
IotaDevice* iota_device_create(IotaTrait** traits, size_t trait_count);

/**
 * Destroys the device and associated traits.
 */
void iota_device_destroy(IotaDevice* device);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_DEVICE_H_
