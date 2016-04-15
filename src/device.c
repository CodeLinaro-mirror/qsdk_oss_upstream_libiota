// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/device.h"

#include <stdlib.h>
#include <string.h>

IotaDevice* iota_device_create(IotaTrait** traits, size_t trait_count) {
  IotaDevice* device = (IotaDevice*)malloc(sizeof(IotaDevice));
  *device = (IotaDevice){
      .traits = (IotaTrait**)malloc(trait_count * sizeof(IotaTrait*)),
      .trait_count = trait_count,
  };
  memcpy(device->traits, traits, trait_count * sizeof(IotaTrait*));
  return device;
}

void iota_device_destroy(IotaDevice* device) {
  if (device->traits != NULL) {
    for (size_t i = 0; i < device->trait_count; ++i) {
      if (device->traits[i]->vtable->destroy != NULL) {
        device->traits[i]->vtable->destroy(device->traits[i]);
      } else {
        free(device->traits[i]);
      }
    }
    free(device->traits);
    device->traits = NULL;
    device->trait_count = 0;
  }
  free(device);
}
