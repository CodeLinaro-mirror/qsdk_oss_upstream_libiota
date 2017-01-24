/*
 * Copyright 2017 Google Inc.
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
// SOURCE: gwv/goog/interfaces/television.proto

#include "include/iota/schema/interfaces/goog_television.h"

#include "iota/alloc.h"

#include "src/schema/interface.h"
#include "src/iota_assert.h"

struct GoogTelevision_ {
  IotaInterface base;
  GoogOnOff* power_switch;
  GoogVolumeSetting* volume_setting;
  GoogVideoInputs* video_inputs;
};

/** Base IotaInterface* version of the destroy method. */
void GoogTelevision_destroy_(IotaInterface* self) {
  GoogTelevision_destroy((GoogTelevision*)self);
}

/** Base IotaInterface* version of the get_trait_count method. */
uint16_t GoogTelevision_get_trait_count_(IotaInterface* self) {
  return GoogTelevision_get_trait_count((GoogTelevision*)self);
}

/** Base IotaInterface* version of the get_traits method. */
void GoogTelevision_get_traits_(IotaInterface* self,
                                IotaTrait** traits,
                                uint16_t expected_trait_count) {
  GoogTelevision_get_traits((GoogTelevision*)self, traits,
                            expected_trait_count);
}

/** Base IotaInterface* version of the release_traits method. */
void GoogTelevision_release_traits_(IotaInterface* self) {
  GoogTelevision_release_traits((GoogTelevision*)self);
}

/** IotaInterface vtable for the GoogTelevision interface. */
static const IotaInterfaceVtable GoogTelevision_vtable = {
    .destroy = GoogTelevision_destroy_,
    .get_trait_count = GoogTelevision_get_trait_count_,
    .get_traits = GoogTelevision_get_traits_,
    .release_traits = GoogTelevision_release_traits_,
};

const char kGoogTelevision_DeviceKindName[] = "tv";
const IotaDeviceKindCode kGoogTelevision_DeviceKindCode = {.bytes = "AR"};

GoogTelevision* GoogTelevision_create(uint32_t optional_components) {
  GoogTelevision* self = (GoogTelevision*)IOTA_ALLOC(sizeof(GoogTelevision));
  IOTA_ASSERT(self != NULL, "Allocation failure");

  *self = (GoogTelevision){
      .base = iota_interface_create(&GoogTelevision_vtable,
                                    &kGoogTelevision_DeviceKindName[0],
                                    &kGoogTelevision_DeviceKindCode)};

  self->power_switch = GoogOnOff_create("powerSwitch");

  self->volume_setting = GoogVolumeSetting_create("volumeSetting");

  if (optional_components & GoogTelevision_WITH_VIDEO_INPUTS) {
    self->video_inputs = GoogVideoInputs_create("videoInputs");
  }

  IOTA_LOG_MEMORY_STATS("GoogTelevision_interface_create");
  return self;
}

void GoogTelevision_destroy(GoogTelevision* self) {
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

uint16_t GoogTelevision_get_trait_count(GoogTelevision* self) {
  uint16_t trait_count = 0;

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

void GoogTelevision_get_traits(GoogTelevision* self,
                               IotaTrait** traits,
                               uint16_t expected_trait_count) {
  uint16_t trait_count = 0;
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

void GoogTelevision_release_traits(GoogTelevision* self) {
  self->power_switch = NULL;
  self->volume_setting = NULL;
  self->video_inputs = NULL;
}

GoogOnOff* GoogTelevision_get_power_switch(GoogTelevision* self) {
  return self->power_switch;
}

GoogVolumeSetting* GoogTelevision_get_volume_setting(GoogTelevision* self) {
  return self->volume_setting;
}

GoogVideoInputs* GoogTelevision_get_video_inputs(GoogTelevision* self) {
  return self->video_inputs;
}
