// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/device.h"

#include <stdlib.h>
#include <string.h>

#include "iota/alloc.h"
#include "iota/trait/gen/goog_device.h"
#include "src/iota_assert.h"

IotaDevice* iota_device_create(IotaTrait** traits,
                               size_t trait_count,
                               const IotaDeviceKind device_kind,
                               const IotaModelManifestId model_manifest_id) {
  if (strnlen(&model_manifest_id.bytes[0], 6) != 5) {
    IOTA_ASSERT(false, "Invalid model manifest id: %s",
                &model_manifest_id.bytes[0]);
    return NULL;
  }

  IotaDevice* device = (IotaDevice*)IOTA_ALLOC(sizeof(IotaDevice));
  *device = (IotaDevice){
      .traits = (IotaTrait**)IOTA_ALLOC((trait_count + 1) * sizeof(IotaTrait*)),
      .trait_count = trait_count + 1,
      .device_kind = device_kind,
      .model_manifest_id = model_manifest_id,
  };

  GoogDevice* goog_device = GoogDevice_create("device", NULL);
  // Failsafe defaults.
  GoogDevice_set_state(goog_device,
                       (GoogDevice_State){.name = "unknown",
                                          .description = "unknown",
                                          .hardware_id = "unknown",
                                          .serial_number = "unknown",
                                          .firmware_version = "unknown"});
  // Common setup.
  iota_trait_set_parent_device((IotaTrait*)goog_device, device);
  iota_trait_reset_state_version((IotaTrait*)goog_device);

  device->traits[0] = (IotaTrait*)goog_device;

  for (size_t i = 0; i < trait_count; ++i) {
    device->traits[i + 1] = traits[i];
    iota_trait_set_parent_device(device->traits[i + 1], device);
    iota_trait_reset_state_version(device->traits[i + 1]);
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

GoogDevice* iota_device_get_goog_device(IotaDevice* device) {
  // We always put the GoogDevice at the front.
  return (GoogDevice*)device->traits[0];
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

IotaDeviceKind iota_device_get_kind(const IotaDevice* device) {
  return device->device_kind;
}

const char* iota_device_get_kind_string(const IotaDevice* device) {
  switch (device->device_kind) {
    case kIotaDeviceKindLight:
      return "light";

    case kIotaDeviceKindOutlet:
      return "outlet";

    case kIotaDeviceKindVendor:
      return "vendor";

    default:
      return "unknown";
  }
}

IotaStateVersion iota_device_get_state_version(const IotaDevice* device) {
  return device->state_version;
}
