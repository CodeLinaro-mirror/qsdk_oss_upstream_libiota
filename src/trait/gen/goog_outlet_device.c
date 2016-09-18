/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/interfaces/outlet_device.proto

#include "include/iota/trait/gen/goog_outlet_device.h"

#include "iota/alloc.h"

#include "src/trait/interface.h"
#include "src/iota_assert.h"

struct GoogOutletDevice_ {
  IotaInterface base;
  GoogDevice* device;
  GoogOnOff* power_switch;
  GoogBrightness* dimmer;
};

/** Base IotaInterface* version of the destroy method. */
void GoogOutletDevice_destroy_(IotaInterface* self) {
  GoogOutletDevice_destroy((GoogOutletDevice*)self);
}

/** Base IotaInterface* version of the get_trait_count method. */
uint16_t GoogOutletDevice_get_trait_count_(IotaInterface* self) {
  return GoogOutletDevice_get_trait_count((GoogOutletDevice*)self);
}

/** Base IotaInterface* version of the get_traits method. */
void GoogOutletDevice_get_traits_(IotaInterface* self,
                                  IotaTrait** traits,
                                  uint16_t expected_trait_count) {
  GoogOutletDevice_get_traits((GoogOutletDevice*)self, traits,
                              expected_trait_count);
}

/** Base IotaInterface* version of the release_traits method. */
void GoogOutletDevice_release_traits_(IotaInterface* self) {
  GoogOutletDevice_release_traits((GoogOutletDevice*)self);
}

/** IotaInterface vtable for the GoogOutletDevice interface. */
static const IotaInterfaceVtable GoogOutletDevice_vtable = {
    .destroy = GoogOutletDevice_destroy_,
    .get_trait_count = GoogOutletDevice_get_trait_count_,
    .get_traits = GoogOutletDevice_get_traits_,
    .release_traits = GoogOutletDevice_release_traits_,
};

const char kGoogOutletDevice_DeviceKindName[] = "outlet";
const IotaDeviceKindCode kGoogOutletDevice_DeviceKindCode = {.bytes = "AG"};

GoogOutletDevice* GoogOutletDevice_create(uint32_t optional_components,
                                          void* user_data) {
  GoogOutletDevice* self =
      (GoogOutletDevice*)IOTA_ALLOC(sizeof(GoogOutletDevice));
  IOTA_ASSERT(self != NULL, "Allocation failure");

  *self = (GoogOutletDevice){
      .base = iota_interface_create(&GoogOutletDevice_vtable,
                                    &kGoogOutletDevice_DeviceKindName[0],
                                    &kGoogOutletDevice_DeviceKindCode)};

  self->device = GoogDevice_create("device", user_data);

  self->power_switch = GoogOnOff_create("powerSwitch", user_data);

  if (optional_components & GOOG_OUTLET_DEVICE_WITH_DIMMER) {
    self->dimmer = GoogBrightness_create("dimmer", user_data);
  }

  return self;
}

void GoogOutletDevice_destroy(GoogOutletDevice* self) {
  if (self->device) {
    GoogDevice_destroy(self->device);
  }
  if (self->power_switch) {
    GoogOnOff_destroy(self->power_switch);
  }
  if (self->dimmer) {
    GoogBrightness_destroy(self->dimmer);
  }
  IOTA_FREE(self);
}

uint16_t GoogOutletDevice_get_trait_count(GoogOutletDevice* self) {
  uint16_t trait_count = 0;

  if (self->device) {
    trait_count++;
  }
  if (self->power_switch) {
    trait_count++;
  }
  if (self->dimmer) {
    trait_count++;
  }
  return trait_count;
}

void GoogOutletDevice_get_traits(GoogOutletDevice* self,
                                 IotaTrait** traits,
                                 uint16_t expected_trait_count) {
  uint16_t trait_count = 0;
  if (self->device) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->device;
    trait_count++;
  }
  if (self->power_switch) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->power_switch;
    trait_count++;
  }
  if (self->dimmer) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->dimmer;
    trait_count++;
  }
}

void GoogOutletDevice_release_traits(GoogOutletDevice* self) {
  self->device = NULL;
  self->power_switch = NULL;
  self->dimmer = NULL;
}

GoogDevice* GoogOutletDevice_get_device(GoogOutletDevice* self) {
  return self->device;
}

GoogOnOff* GoogOutletDevice_get_power_switch(GoogOutletDevice* self) {
  return self->power_switch;
}

GoogBrightness* GoogOutletDevice_get_dimmer(GoogOutletDevice* self) {
  return self->dimmer;
}
