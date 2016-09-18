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
// SOURCE: gwv/goog/interfaces/light_device.proto

#include "include/iota/trait/gen/goog_light_device.h"

#include "iota/alloc.h"

#include "src/trait/interface.h"
#include "src/iota_assert.h"

struct GoogLightDevice_ {
  IotaInterface base;
  GoogDevice* device;
  GoogOnOff* power_switch;
  GoogBrightness* dimmer;
  GoogColorXy* color_xy;
  GoogColorTemp* color_temp;
  GoogColorMode* color_mode;
};

/** Base IotaInterface* version of the destroy method. */
void GoogLightDevice_destroy_(IotaInterface* self) {
  GoogLightDevice_destroy((GoogLightDevice*)self);
}

/** Base IotaInterface* version of the get_trait_count method. */
uint16_t GoogLightDevice_get_trait_count_(IotaInterface* self) {
  return GoogLightDevice_get_trait_count((GoogLightDevice*)self);
}

/** Base IotaInterface* version of the get_traits method. */
void GoogLightDevice_get_traits_(IotaInterface* self,
                                 IotaTrait** traits,
                                 uint16_t expected_trait_count) {
  GoogLightDevice_get_traits((GoogLightDevice*)self, traits,
                             expected_trait_count);
}

/** Base IotaInterface* version of the release_traits method. */
void GoogLightDevice_release_traits_(IotaInterface* self) {
  GoogLightDevice_release_traits((GoogLightDevice*)self);
}

/** IotaInterface vtable for the GoogLightDevice interface. */
static const IotaInterfaceVtable GoogLightDevice_vtable = {
    .destroy = GoogLightDevice_destroy_,
    .get_trait_count = GoogLightDevice_get_trait_count_,
    .get_traits = GoogLightDevice_get_traits_,
    .release_traits = GoogLightDevice_release_traits_,
};

const char kGoogLightDevice_DeviceKindName[] = "light";
const IotaDeviceKindCode kGoogLightDevice_DeviceKindCode = {.bytes = "AI"};

GoogLightDevice* GoogLightDevice_create(uint32_t optional_components,
                                        void* user_data) {
  GoogLightDevice* self = (GoogLightDevice*)IOTA_ALLOC(sizeof(GoogLightDevice));
  IOTA_ASSERT(self != NULL, "Allocation failure");

  *self = (GoogLightDevice){
      .base = iota_interface_create(&GoogLightDevice_vtable,
                                    &kGoogLightDevice_DeviceKindName[0],
                                    &kGoogLightDevice_DeviceKindCode)};

  self->device = GoogDevice_create("device", user_data);

  self->power_switch = GoogOnOff_create("powerSwitch", user_data);

  if (optional_components & GOOG_LIGHT_DEVICE_WITH_DIMMER) {
    self->dimmer = GoogBrightness_create("dimmer", user_data);
  }

  if (optional_components & GOOG_LIGHT_DEVICE_WITH_COLOR_XY) {
    self->color_xy = GoogColorXy_create("colorXy", user_data);
  }

  if (optional_components & GOOG_LIGHT_DEVICE_WITH_COLOR_TEMP) {
    self->color_temp = GoogColorTemp_create("colorTemp", user_data);
  }

  if (optional_components & GOOG_LIGHT_DEVICE_WITH_COLOR_MODE) {
    self->color_mode = GoogColorMode_create("colorMode", user_data);
  }

  return self;
}

void GoogLightDevice_destroy(GoogLightDevice* self) {
  if (self->device) {
    GoogDevice_destroy(self->device);
  }
  if (self->power_switch) {
    GoogOnOff_destroy(self->power_switch);
  }
  if (self->dimmer) {
    GoogBrightness_destroy(self->dimmer);
  }
  if (self->color_xy) {
    GoogColorXy_destroy(self->color_xy);
  }
  if (self->color_temp) {
    GoogColorTemp_destroy(self->color_temp);
  }
  if (self->color_mode) {
    GoogColorMode_destroy(self->color_mode);
  }
  IOTA_FREE(self);
}

uint16_t GoogLightDevice_get_trait_count(GoogLightDevice* self) {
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
  if (self->color_xy) {
    trait_count++;
  }
  if (self->color_temp) {
    trait_count++;
  }
  if (self->color_mode) {
    trait_count++;
  }
  return trait_count;
}

void GoogLightDevice_get_traits(GoogLightDevice* self,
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
  if (self->color_xy) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->color_xy;
    trait_count++;
  }
  if (self->color_temp) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->color_temp;
    trait_count++;
  }
  if (self->color_mode) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->color_mode;
    trait_count++;
  }
}

void GoogLightDevice_release_traits(GoogLightDevice* self) {
  self->device = NULL;
  self->power_switch = NULL;
  self->dimmer = NULL;
  self->color_xy = NULL;
  self->color_temp = NULL;
  self->color_mode = NULL;
}

GoogDevice* GoogLightDevice_get_device(GoogLightDevice* self) {
  return self->device;
}

GoogOnOff* GoogLightDevice_get_power_switch(GoogLightDevice* self) {
  return self->power_switch;
}

GoogBrightness* GoogLightDevice_get_dimmer(GoogLightDevice* self) {
  return self->dimmer;
}

GoogColorXy* GoogLightDevice_get_color_xy(GoogLightDevice* self) {
  return self->color_xy;
}

GoogColorTemp* GoogLightDevice_get_color_temp(GoogLightDevice* self) {
  return self->color_temp;
}

GoogColorMode* GoogLightDevice_get_color_mode(GoogLightDevice* self) {
  return self->color_mode;
}
