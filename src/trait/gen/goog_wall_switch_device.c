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
// SOURCE: gwv/goog/interfaces/wall_switch_device.proto

#include "include/iota/trait/gen/goog_wall_switch_device.h"

#include "iota/alloc.h"

#include "src/trait/interface.h"
#include "src/iota_assert.h"

struct GoogWallSwitchDevice_ {
  IotaInterface base;
  GoogDevice* device;
  GoogOnOff* power_switch;
  GoogBrightness* dimmer;
};

/** Base IotaInterface* version of the destroy method. */
void GoogWallSwitchDevice_destroy_(IotaInterface* self) {
  GoogWallSwitchDevice_destroy((GoogWallSwitchDevice*)self);
}

/** Base IotaInterface* version of the get_trait_count method. */
uint16_t GoogWallSwitchDevice_get_trait_count_(IotaInterface* self) {
  return GoogWallSwitchDevice_get_trait_count((GoogWallSwitchDevice*)self);
}

/** Base IotaInterface* version of the get_traits method. */
void GoogWallSwitchDevice_get_traits_(IotaInterface* self,
                                      IotaTrait** traits,
                                      uint16_t expected_trait_count) {
  GoogWallSwitchDevice_get_traits((GoogWallSwitchDevice*)self, traits,
                                  expected_trait_count);
}

/** Base IotaInterface* version of the release_traits method. */
void GoogWallSwitchDevice_release_traits_(IotaInterface* self) {
  GoogWallSwitchDevice_release_traits((GoogWallSwitchDevice*)self);
}

/** IotaInterface vtable for the GoogWallSwitchDevice interface. */
static const IotaInterfaceVtable GoogWallSwitchDevice_vtable = {
    .destroy = GoogWallSwitchDevice_destroy_,
    .get_trait_count = GoogWallSwitchDevice_get_trait_count_,
    .get_traits = GoogWallSwitchDevice_get_traits_,
    .release_traits = GoogWallSwitchDevice_release_traits_,
};

const char kGoogWallSwitchDevice_DeviceKindName[] = "switch";
const IotaDeviceKindCode kGoogWallSwitchDevice_DeviceKindCode = {.bytes = "AQ"};

GoogWallSwitchDevice* GoogWallSwitchDevice_create(uint32_t optional_components,
                                                  void* user_data) {
  GoogWallSwitchDevice* self =
      (GoogWallSwitchDevice*)IOTA_ALLOC(sizeof(GoogWallSwitchDevice));
  IOTA_ASSERT(self != NULL, "Allocation failure");

  *self = (GoogWallSwitchDevice){
      .base = iota_interface_create(&GoogWallSwitchDevice_vtable,
                                    &kGoogWallSwitchDevice_DeviceKindName[0],
                                    &kGoogWallSwitchDevice_DeviceKindCode)};

  self->device = GoogDevice_create("device", user_data);

  self->power_switch = GoogOnOff_create("powerSwitch", user_data);

  if (optional_components & GOOG_WALL_SWITCH_DEVICE_WITH_DIMMER) {
    self->dimmer = GoogBrightness_create("dimmer", user_data);
  }

  return self;
}

void GoogWallSwitchDevice_destroy(GoogWallSwitchDevice* self) {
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

uint16_t GoogWallSwitchDevice_get_trait_count(GoogWallSwitchDevice* self) {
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

void GoogWallSwitchDevice_get_traits(GoogWallSwitchDevice* self,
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

void GoogWallSwitchDevice_release_traits(GoogWallSwitchDevice* self) {
  self->device = NULL;
  self->power_switch = NULL;
  self->dimmer = NULL;
}

GoogDevice* GoogWallSwitchDevice_get_device(GoogWallSwitchDevice* self) {
  return self->device;
}

GoogOnOff* GoogWallSwitchDevice_get_power_switch(GoogWallSwitchDevice* self) {
  return self->power_switch;
}

GoogBrightness* GoogWallSwitchDevice_get_dimmer(GoogWallSwitchDevice* self) {
  return self->dimmer;
}
