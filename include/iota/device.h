// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_DEVICE_H_
#define LIBIOTA_INCLUDE_IOTA_DEVICE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

#include "iota/provider/storage.h"
#include "iota/settings.h"
#include "iota/trait/trait.h"

typedef struct IotaDevice_ IotaDevice;

/**
 * Model manifest id used in the device draft sent to the server.
 */
typedef struct {
  // Model manifest ids are a null terminated five byte string.
  char bytes[6];
} IotaModelManifestId;

/**
 * Enumeration of device kinds to be used in the device draft.
 */
typedef enum {
  kIotaDeviceKindUnknown = 0,
  kIotaDeviceKindLight,
  kIotaDeviceKindOutlet,
  kIotaDeviceKindVendor
} IotaDeviceKind;

/**
 * Mallocs and initializes an IotaDevice.
 *
 * Copies the traits array and takes ownership of the contained traits.  The
 * traits will be valid until iota_device_destroy.
 *
 * Caller maintains ownership of the traits array.
 */
IotaDevice* iota_device_create(IotaTrait** traits,
                               size_t trait_count,
                               const IotaDeviceKind device_kind,
                               const IotaModelManifestId model_manifest_id);

/**
 * Destroys the device and associated traits.
 */
void iota_device_destroy(IotaDevice* device);

/** Returns the ith IotaTrait*.  Must be between 0 and num_traits. */
const IotaTrait* iota_device_get_trait_const(const IotaDevice* device,
                                             size_t i);

/** Returns the ith IotaTrait*.  Must be between 0 and num_traits. */
IotaTrait* iota_device_get_trait(IotaDevice* device, size_t i);

/** Returns the count of top-level traits. */
size_t iota_device_get_trait_count(const IotaDevice* device);

/** Returns the device kind. */
IotaDeviceKind iota_device_get_kind(const IotaDevice* device);

/**
 * Returns a string representation of the device kind, suitable for use in
 * a device draft.
 */
const char* iota_device_get_kind_string(const IotaDevice* device);

/**
 * Returns the version number representing the current device trait state.
 *
 * The version number is a monotonic id that can be used to detect changes in
 * the state that need to be propagated elsewhere.
 */
IotaStateVersion iota_device_get_state_version(const IotaDevice* device);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_DEVICE_H_
