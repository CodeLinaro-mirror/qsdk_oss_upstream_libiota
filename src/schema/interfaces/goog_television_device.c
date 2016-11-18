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
// SOURCE: gwv/goog/interfaces/television_device.proto

#include "include/iota/schema/interfaces/goog_television_device.h"

#include "iota/alloc.h"

#include "src/schema/interface.h"
#include "src/iota_assert.h"

struct GoogTelevisionDevice_ {
  IotaInterface base;
  GoogDevice* device;
  GoogOnOff* power_switch;
  GoogVolumeSetting* volume_setting;
  GoogVideoInputs* video_inputs;
};

/** Base IotaInterface* version of the destroy method. */
void GoogTelevisionDevice_destroy_(IotaInterface* self) {
  GoogTelevisionDevice_destroy((GoogTelevisionDevice*)self);
}

/** Base IotaInterface* version of the get_trait_count method. */
uint16_t GoogTelevisionDevice_get_trait_count_(IotaInterface* self) {
  return GoogTelevisionDevice_get_trait_count((GoogTelevisionDevice*)self);
}

/** Base IotaInterface* version of the get_traits method. */
void GoogTelevisionDevice_get_traits_(IotaInterface* self,
                                      IotaTrait** traits,
                                      uint16_t expected_trait_count) {
  GoogTelevisionDevice_get_traits((GoogTelevisionDevice*)self, traits,
                                  expected_trait_count);
}

/** Base IotaInterface* version of the release_traits method. */
void GoogTelevisionDevice_release_traits_(IotaInterface* self) {
  GoogTelevisionDevice_release_traits((GoogTelevisionDevice*)self);
}

/** IotaInterface vtable for the GoogTelevisionDevice interface. */
static const IotaInterfaceVtable GoogTelevisionDevice_vtable = {
    .destroy = GoogTelevisionDevice_destroy_,
    .get_trait_count = GoogTelevisionDevice_get_trait_count_,
    .get_traits = GoogTelevisionDevice_get_traits_,
    .release_traits = GoogTelevisionDevice_release_traits_,
};

const char kGoogTelevisionDevice_DeviceKindName[] = "tv";
const IotaDeviceKindCode kGoogTelevisionDevice_DeviceKindCode = {.bytes = "AR"};

GoogTelevisionDevice* GoogTelevisionDevice_create(
    uint32_t optional_components) {
  GoogTelevisionDevice* self =
      (GoogTelevisionDevice*)IOTA_ALLOC(sizeof(GoogTelevisionDevice));
  IOTA_ASSERT(self != NULL, "Allocation failure");

  *self = (GoogTelevisionDevice){
      .base = iota_interface_create(&GoogTelevisionDevice_vtable,
                                    &kGoogTelevisionDevice_DeviceKindName[0],
                                    &kGoogTelevisionDevice_DeviceKindCode)};

  self->device = GoogDevice_create("device");

  self->power_switch = GoogOnOff_create("powerSwitch");

  self->volume_setting = GoogVolumeSetting_create("volumeSetting");

  if (optional_components & GoogTelevisionDevice_WITH_VIDEO_INPUTS) {
    self->video_inputs = GoogVideoInputs_create("videoInputs");
  }

  IOTA_LOG_MEMORY_STATS("GoogTelevisionDevice_interface_create");
  return self;
}

void GoogTelevisionDevice_destroy(GoogTelevisionDevice* self) {
  if (self->device) {
    GoogDevice_destroy(self->device);
  }
  if (self->power_switch) {
    GoogOnOff_destroy(self->power_switch);
  }
  if (self->volume_setting) {
    GoogVolumeSetting_destroy(self->volume_setting);
  }
  if (self->video_inputs) {
    GoogVideoInputs_destroy(self->video_inputs);
  }
  IOTA_FREE(self);
}

uint16_t GoogTelevisionDevice_get_trait_count(GoogTelevisionDevice* self) {
  uint16_t trait_count = 0;

  if (self->device) {
    trait_count++;
  }
  if (self->power_switch) {
    trait_count++;
  }
  if (self->volume_setting) {
    trait_count++;
  }
  if (self->video_inputs) {
    trait_count++;
  }
  return trait_count;
}

void GoogTelevisionDevice_get_traits(GoogTelevisionDevice* self,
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
  if (self->volume_setting) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->volume_setting;
    trait_count++;
  }
  if (self->video_inputs) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->video_inputs;
    trait_count++;
  }
}

void GoogTelevisionDevice_release_traits(GoogTelevisionDevice* self) {
  self->device = NULL;
  self->power_switch = NULL;
  self->volume_setting = NULL;
  self->video_inputs = NULL;
}

GoogDevice* GoogTelevisionDevice_get_device(GoogTelevisionDevice* self) {
  return self->device;
}

GoogOnOff* GoogTelevisionDevice_get_power_switch(GoogTelevisionDevice* self) {
  return self->power_switch;
}

GoogVolumeSetting* GoogTelevisionDevice_get_volume_setting(
    GoogTelevisionDevice* self) {
  return self->volume_setting;
}

GoogVideoInputs* GoogTelevisionDevice_get_video_inputs(
    GoogTelevisionDevice* self) {
  return self->video_inputs;
}
