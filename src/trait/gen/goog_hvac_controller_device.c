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
// SOURCE: gwv/goog/interfaces/hvac_controller_device.proto

#include "include/iota/trait/gen/goog_hvac_controller_device.h"

#include "iota/alloc.h"

#include "src/trait/interface.h"
#include "src/iota_assert.h"

struct GoogHvacControllerDevice_ {
  IotaInterface base;
  GoogDevice* device;
  GoogHvacSubsystemController* heat_subsystem;
  GoogTempSetting* heat_setting;
  GoogHvacSubsystemController* cool_subsystem;
  GoogTempSetting* cool_setting;
  GoogHvacSubsystemController* heat_cool_subsystem;
  GoogTempRangeSetting* heat_cool_setting;
  GoogHvacSubsystemController* fan_subsystem;
  GoogTempSensor* ambient_air_temperature;
  GoogHumiditySensor* ambient_air_humidity;
  GoogTempUnitsSetting* display_units;
};

/** Base IotaInterface* version of the destroy method. */
void GoogHvacControllerDevice_destroy_(IotaInterface* self) {
  GoogHvacControllerDevice_destroy((GoogHvacControllerDevice*)self);
}

/** Base IotaInterface* version of the get_trait_count method. */
uint16_t GoogHvacControllerDevice_get_trait_count_(IotaInterface* self) {
  return GoogHvacControllerDevice_get_trait_count(
      (GoogHvacControllerDevice*)self);
}

/** Base IotaInterface* version of the get_traits method. */
void GoogHvacControllerDevice_get_traits_(IotaInterface* self,
                                          IotaTrait** traits,
                                          uint16_t expected_trait_count) {
  GoogHvacControllerDevice_get_traits((GoogHvacControllerDevice*)self, traits,
                                      expected_trait_count);
}

/** Base IotaInterface* version of the release_traits method. */
void GoogHvacControllerDevice_release_traits_(IotaInterface* self) {
  GoogHvacControllerDevice_release_traits((GoogHvacControllerDevice*)self);
}

/** IotaInterface vtable for the GoogHvacControllerDevice interface. */
static const IotaInterfaceVtable GoogHvacControllerDevice_vtable = {
    .destroy = GoogHvacControllerDevice_destroy_,
    .get_trait_count = GoogHvacControllerDevice_get_trait_count_,
    .get_traits = GoogHvacControllerDevice_get_traits_,
    .release_traits = GoogHvacControllerDevice_release_traits_,
};

const char kGoogHvacControllerDevice_DeviceKindName[] = "acHeating";
const IotaDeviceKindCode kGoogHvacControllerDevice_DeviceKindCode = {.bytes =
                                                                         "AH"};

GoogHvacControllerDevice* GoogHvacControllerDevice_create(
    uint32_t optional_components,
    void* user_data) {
  GoogHvacControllerDevice* self =
      (GoogHvacControllerDevice*)IOTA_ALLOC(sizeof(GoogHvacControllerDevice));
  IOTA_ASSERT(self != NULL, "Allocation failure");

  *self = (GoogHvacControllerDevice){
      .base =
          iota_interface_create(&GoogHvacControllerDevice_vtable,
                                &kGoogHvacControllerDevice_DeviceKindName[0],
                                &kGoogHvacControllerDevice_DeviceKindCode)};

  self->device = GoogDevice_create("device", user_data);

  if (optional_components & GOOG_HVAC_CONTROLLER_DEVICE_WITH_HEAT_SUBSYSTEM) {
    self->heat_subsystem =
        GoogHvacSubsystemController_create("heatSubsystem", user_data);
  }

  if (optional_components & GOOG_HVAC_CONTROLLER_DEVICE_WITH_HEAT_SETTING) {
    self->heat_setting = GoogTempSetting_create("heatSetting", user_data);
  }

  if (optional_components & GOOG_HVAC_CONTROLLER_DEVICE_WITH_COOL_SUBSYSTEM) {
    self->cool_subsystem =
        GoogHvacSubsystemController_create("coolSubsystem", user_data);
  }

  if (optional_components & GOOG_HVAC_CONTROLLER_DEVICE_WITH_COOL_SETTING) {
    self->cool_setting = GoogTempSetting_create("coolSetting", user_data);
  }

  if (optional_components &
      GOOG_HVAC_CONTROLLER_DEVICE_WITH_HEAT_COOL_SUBSYSTEM) {
    self->heat_cool_subsystem =
        GoogHvacSubsystemController_create("heatCoolSubsystem", user_data);
  }

  if (optional_components &
      GOOG_HVAC_CONTROLLER_DEVICE_WITH_HEAT_COOL_SETTING) {
    self->heat_cool_setting =
        GoogTempRangeSetting_create("heatCoolSetting", user_data);
  }

  if (optional_components & GOOG_HVAC_CONTROLLER_DEVICE_WITH_FAN_SUBSYSTEM) {
    self->fan_subsystem =
        GoogHvacSubsystemController_create("fanSubsystem", user_data);
  }

  if (optional_components &
      GOOG_HVAC_CONTROLLER_DEVICE_WITH_AMBIENT_AIR_TEMPERATURE) {
    self->ambient_air_temperature =
        GoogTempSensor_create("ambientAirTemperature", user_data);
  }

  if (optional_components &
      GOOG_HVAC_CONTROLLER_DEVICE_WITH_AMBIENT_AIR_HUMIDITY) {
    self->ambient_air_humidity =
        GoogHumiditySensor_create("ambientAirHumidity", user_data);
  }

  if (optional_components & GOOG_HVAC_CONTROLLER_DEVICE_WITH_DISPLAY_UNITS) {
    self->display_units =
        GoogTempUnitsSetting_create("displayUnits", user_data);
  }

  return self;
}

void GoogHvacControllerDevice_destroy(GoogHvacControllerDevice* self) {
  if (self->device) {
    GoogDevice_destroy(self->device);
  }
  if (self->heat_subsystem) {
    GoogHvacSubsystemController_destroy(self->heat_subsystem);
  }
  if (self->heat_setting) {
    GoogTempSetting_destroy(self->heat_setting);
  }
  if (self->cool_subsystem) {
    GoogHvacSubsystemController_destroy(self->cool_subsystem);
  }
  if (self->cool_setting) {
    GoogTempSetting_destroy(self->cool_setting);
  }
  if (self->heat_cool_subsystem) {
    GoogHvacSubsystemController_destroy(self->heat_cool_subsystem);
  }
  if (self->heat_cool_setting) {
    GoogTempRangeSetting_destroy(self->heat_cool_setting);
  }
  if (self->fan_subsystem) {
    GoogHvacSubsystemController_destroy(self->fan_subsystem);
  }
  if (self->ambient_air_temperature) {
    GoogTempSensor_destroy(self->ambient_air_temperature);
  }
  if (self->ambient_air_humidity) {
    GoogHumiditySensor_destroy(self->ambient_air_humidity);
  }
  if (self->display_units) {
    GoogTempUnitsSetting_destroy(self->display_units);
  }
  IOTA_FREE(self);
}

uint16_t GoogHvacControllerDevice_get_trait_count(
    GoogHvacControllerDevice* self) {
  uint16_t trait_count = 0;

  if (self->device) {
    trait_count++;
  }
  if (self->heat_subsystem) {
    trait_count++;
  }
  if (self->heat_setting) {
    trait_count++;
  }
  if (self->cool_subsystem) {
    trait_count++;
  }
  if (self->cool_setting) {
    trait_count++;
  }
  if (self->heat_cool_subsystem) {
    trait_count++;
  }
  if (self->heat_cool_setting) {
    trait_count++;
  }
  if (self->fan_subsystem) {
    trait_count++;
  }
  if (self->ambient_air_temperature) {
    trait_count++;
  }
  if (self->ambient_air_humidity) {
    trait_count++;
  }
  if (self->display_units) {
    trait_count++;
  }
  return trait_count;
}

void GoogHvacControllerDevice_get_traits(GoogHvacControllerDevice* self,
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
  if (self->heat_subsystem) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->heat_subsystem;
    trait_count++;
  }
  if (self->heat_setting) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->heat_setting;
    trait_count++;
  }
  if (self->cool_subsystem) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->cool_subsystem;
    trait_count++;
  }
  if (self->cool_setting) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->cool_setting;
    trait_count++;
  }
  if (self->heat_cool_subsystem) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->heat_cool_subsystem;
    trait_count++;
  }
  if (self->heat_cool_setting) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->heat_cool_setting;
    trait_count++;
  }
  if (self->fan_subsystem) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->fan_subsystem;
    trait_count++;
  }
  if (self->ambient_air_temperature) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->ambient_air_temperature;
    trait_count++;
  }
  if (self->ambient_air_humidity) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->ambient_air_humidity;
    trait_count++;
  }
  if (self->display_units) {
    IOTA_ASSERT(trait_count < expected_trait_count, "Unexpected trait");
    if (trait_count >= expected_trait_count) {
      return;
    }

    traits[trait_count] = (IotaTrait*)self->display_units;
    trait_count++;
  }
}

void GoogHvacControllerDevice_release_traits(GoogHvacControllerDevice* self) {
  self->device = NULL;
  self->heat_subsystem = NULL;
  self->heat_setting = NULL;
  self->cool_subsystem = NULL;
  self->cool_setting = NULL;
  self->heat_cool_subsystem = NULL;
  self->heat_cool_setting = NULL;
  self->fan_subsystem = NULL;
  self->ambient_air_temperature = NULL;
  self->ambient_air_humidity = NULL;
  self->display_units = NULL;
}

GoogDevice* GoogHvacControllerDevice_get_device(
    GoogHvacControllerDevice* self) {
  return self->device;
}

GoogHvacSubsystemController* GoogHvacControllerDevice_get_heat_subsystem(
    GoogHvacControllerDevice* self) {
  return self->heat_subsystem;
}

GoogTempSetting* GoogHvacControllerDevice_get_heat_setting(
    GoogHvacControllerDevice* self) {
  return self->heat_setting;
}

GoogHvacSubsystemController* GoogHvacControllerDevice_get_cool_subsystem(
    GoogHvacControllerDevice* self) {
  return self->cool_subsystem;
}

GoogTempSetting* GoogHvacControllerDevice_get_cool_setting(
    GoogHvacControllerDevice* self) {
  return self->cool_setting;
}

GoogHvacSubsystemController* GoogHvacControllerDevice_get_heat_cool_subsystem(
    GoogHvacControllerDevice* self) {
  return self->heat_cool_subsystem;
}

GoogTempRangeSetting* GoogHvacControllerDevice_get_heat_cool_setting(
    GoogHvacControllerDevice* self) {
  return self->heat_cool_setting;
}

GoogHvacSubsystemController* GoogHvacControllerDevice_get_fan_subsystem(
    GoogHvacControllerDevice* self) {
  return self->fan_subsystem;
}

GoogTempSensor* GoogHvacControllerDevice_get_ambient_air_temperature(
    GoogHvacControllerDevice* self) {
  return self->ambient_air_temperature;
}

GoogHumiditySensor* GoogHvacControllerDevice_get_ambient_air_humidity(
    GoogHvacControllerDevice* self) {
  return self->ambient_air_humidity;
}

GoogTempUnitsSetting* GoogHvacControllerDevice_get_display_units(
    GoogHvacControllerDevice* self) {
  return self->display_units;
}
