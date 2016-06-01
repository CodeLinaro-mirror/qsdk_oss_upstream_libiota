// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_DEVICE_H_
#define LIBIOTA_SRC_DEVICE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/device.h"
#include "src/trait/trait.h"

struct IotaDevice_ {
  IotaTrait** traits;
  size_t trait_count;
  IotaDeviceKind device_kind;
  IotaModelManifestId model_manifest_id;
  IotaStateVersion state_version;
  IotaStorageProvider* storage;
};

bool iota_device_run(IotaDevice* device);

static inline IotaStateVersion iota_device_notify_state_change_(
    IotaDevice* device) {
  return ++device->state_version;
}

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_DEVICE_H_
