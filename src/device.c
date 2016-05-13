// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/device.h"

#include <stdlib.h>
#include <string.h>

#include "iota/alloc.h"

IotaDevice* iota_device_create(IotaTrait** traits, size_t trait_count) {
  IotaDevice* device = (IotaDevice*)IOTA_ALLOC(sizeof(IotaDevice));
  *device = (IotaDevice){
      .traits = (IotaTrait**)IOTA_ALLOC(trait_count * sizeof(IotaTrait*)),
      .trait_count = trait_count,
  };
  for (size_t i = 0; i < trait_count; ++i) {
    device->traits[i] = traits[i];
    iota_trait_set_parent_device(device->traits[i], device);
    iota_trait_reset_state_version(device->traits[i]);
  }
  return device;
}

void iota_device_destroy(IotaDevice* device) {
  if (device->traits != NULL) {
    for (size_t i = 0; i < device->trait_count; ++i) {
      if (device->traits[i]->vtable->destroy != NULL) {
        device->traits[i]->vtable->destroy(device->traits[i]);
      } else {
        IOTA_FREE(device->traits[i]);
      }
    }
    IOTA_FREE(device->traits);
    device->traits = NULL;
    device->trait_count = 0;
  }
  IOTA_FREE(device);
}

const IotaTrait* iota_device_get_trait_const(const IotaDevice* device,
                                             size_t i) {
  return device->traits[i];
}

IotaTrait* iota_device_get_trait(IotaDevice* device, size_t i) {
  return device->traits[i];
}

size_t iota_device_get_trait_count(const IotaDevice* device) {
  return device->trait_count;
}

IotaStateVersion iota_device_get_state_version(const IotaDevice* device) {
  return device->state_version;
}
