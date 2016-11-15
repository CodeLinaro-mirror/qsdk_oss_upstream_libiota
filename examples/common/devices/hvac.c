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
#include "examples/common/devices/hvac.h"

#include "iota/log.h"
#include "iota/status.h"
#include "iota/version.h"

// Extern methods implemented by application to change the physical state of the
// device.
extern IotaStatus (*app_subsystem_set_controller_mode)(
    GoogHvacSubsystemController_ControllerMode controller_mode);
extern IotaStatus (*app_subsystem_set_display_units)(
    GoogTempUnitsSetting_TemperatureUnits units);
extern IotaStatus (*app_subsystem_set_temperature_setting)(float degrees_celsius);

extern IotaDaemon* g_iota_daemon;
extern GoogHvacControllerDevice* g_hvac;

static void display_subsystem_state_(
    const char* subsystem_name,
    GoogHvacSubsystemController_State* subsystem) {
  IOTA_LOG_INFO("%s Mode: %s State: %s", subsystem_name,
                GoogHvacSubsystemController_ControllerMode_value_to_str(
                    IOTA_MAP_GET(subsystem, controller_mode)),
                GoogHvacSubsystemController_SubsystemState_value_to_str(
                    IOTA_MAP_GET(subsystem, subsystem_state)));
}

void example_hvac_set_controller_mode(
    GoogHvacSubsystemController* subsystem,
    GoogHvacSubsystemController_ControllerMode controller_mode) {
  IotaStatus status = (app_subsystem_set_controller_mode)
                          ? app_subsystem_set_controller_mode(controller_mode)
                          : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set controller mode to %s",
                   GoogHvacSubsystemController_ControllerMode_value_to_str(
                       controller_mode));
    return;
  }
  IOTA_MAP_SET(GoogHvacSubsystemController_get_state(subsystem),
               controller_mode, controller_mode);

  if (controller_mode == GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED) {
    IOTA_MAP_SET(GoogHvacSubsystemController_get_state(subsystem),
                 subsystem_state,
                 GoogHvacSubsystemController_SUBSYSTEM_STATE_OFF);
  }
  IOTA_LOG_INFO(
      "Controller Mode: %s",
      GoogHvacSubsystemController_ControllerMode_value_to_str(controller_mode));
}

void example_hvac_set_display_units(
    GoogTempUnitsSetting* temp_setting,
    GoogTempUnitsSetting_TemperatureUnits units) {
  IotaStatus status = (app_subsystem_set_display_units)
                          ? app_subsystem_set_display_units(units)
                          : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set temp setting unit %s",
                   GoogTempUnitsSetting_TemperatureUnits_value_to_str(units));
    return;
  }

  IOTA_LOG_INFO("Units: %s",
                GoogTempUnitsSetting_TemperatureUnits_value_to_str(units));
  IOTA_MAP_SET(GoogTempUnitsSetting_get_state(temp_setting), units, units);
}

void example_hvac_set_temp_setting(GoogTempSetting* temp_setting,
                                   float degrees_celsius) {
  IotaStatus status = (app_subsystem_set_temperature_setting)
      ? app_subsystem_set_temperature_setting(degrees_celsius)
      : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set temp setting");
    return;
  }

  IOTA_LOG_INFO("Temperature Setting: %ie-2", (int)(degrees_celsius * 100));
  IOTA_MAP_SET(GoogTempSetting_get_state(temp_setting), degrees_celsius,
               degrees_celsius);
}

static IotaTraitCallbackStatus device_setconfig_(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* errors,
    void* user_data) {
  GoogDevice_State* device_state = GoogDevice_get_state(self);
  IOTA_MAP_COPY_IF(params, device_state, name);
  IOTA_MAP_COPY_IF(params, device_state, location);
  IOTA_MAP_COPY_IF(params, device_state, description);

  IotaDaemon* daemon = (IotaDaemon*)user_data;
  IotaStatus status = iota_daemon_write_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to save device state: %d\n", status);
  } else {
    if (IOTA_MAP_HAS(params, name)) {
      IOTA_LOG_INFO("Device Name set to %s", IOTA_MAP_GET(params, name));
    }
    if (IOTA_MAP_HAS(params, location)) {
      IOTA_LOG_INFO("Device Location set to %s",
                    IOTA_MAP_GET(params, location));
    }
    if (IOTA_MAP_HAS(params, description)) {
      IOTA_LOG_INFO("Device Description set to %s",
                    IOTA_MAP_GET(params, description));
    }
  }
  return kIotaTraitCallbackStatusSuccess;
}

static void multi_hvac_subsystem_controllers_set_(
    GoogHvacSubsystemController_ControllerMode heat,
    GoogHvacSubsystemController_ControllerMode cool,
    GoogHvacSubsystemController_ControllerMode heat_cool) {
  example_hvac_set_controller_mode(
      GoogHvacControllerDevice_get_heat_subsystem(g_hvac), heat);
  example_hvac_set_controller_mode(
      GoogHvacControllerDevice_get_cool_subsystem(g_hvac), cool);
  example_hvac_set_controller_mode(
      GoogHvacControllerDevice_get_heat_cool_subsystem(g_hvac), heat_cool);
}

static void hvac_subsystem_controller_set_state_(
    GoogHvacSubsystemController_State* state,
    GoogHvacSubsystemController_ControllerMode controller_mode,
    GoogHvacSubsystemController_SubsystemState subsystem_state,
    bool supports_mode_disabled,
    bool supports_mode_always_on,
    bool supports_mode_auto) {
  IOTA_MAP_SET(state, controller_mode, controller_mode);
  IOTA_MAP_SET(state, subsystem_state, subsystem_state);
  IOTA_MAP_SET(state, supports_mode_disabled, supports_mode_disabled);
  IOTA_MAP_SET(state, supports_mode_always_on, supports_mode_always_on);
  IOTA_MAP_SET(state, supports_mode_auto, supports_mode_auto);
}

static void initialize_hvac_subsystem_controller_(
    GoogHvacSubsystemController* hvac_subsystem_controller,
    GoogHvacSubsystemController_SetConfig_Handler
        hvac_subsystem_controller_set_config_) {
  GoogHvacSubsystemController_set_callbacks(
      hvac_subsystem_controller, NULL,
      (GoogHvacSubsystemController_Handlers){
          .set_config = hvac_subsystem_controller_set_config_});

  if (hvac_subsystem_controller ==
      GoogHvacControllerDevice_get_fan_subsystem(g_hvac)) {
    hvac_subsystem_controller_set_state_(
        GoogHvacSubsystemController_get_state(hvac_subsystem_controller),
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
        GoogHvacSubsystemController_SUBSYSTEM_STATE_OFF, false, true, true);
  } else {
    hvac_subsystem_controller_set_state_(
        GoogHvacSubsystemController_get_state(hvac_subsystem_controller),
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
        GoogHvacSubsystemController_SUBSYSTEM_STATE_OFF, true, false, true);
  }
}

static void temp_setting_set_state_(GoogTempSetting_State* temp_setting_state,
                                    float minimum_degrees_celsius,
                                    float maximum_degrees_celsius) {
  IOTA_MAP_SET(temp_setting_state, minimum_degrees_celsius,
               minimum_degrees_celsius);
  IOTA_MAP_SET(temp_setting_state, maximum_degrees_celsius,
               maximum_degrees_celsius);
}

static void initialize_hvac_subsystem_controller_with_temp_setting_(
    GoogHvacSubsystemController* hvac_subsystem_controller,
    GoogHvacSubsystemController_SetConfig_Handler
        hvac_subsystem_controller_set_config_,
    GoogTempSetting* temp_setting,
    GoogTempSetting_SetConfig_Handler temp_setting_set_config_) {
  initialize_hvac_subsystem_controller_(hvac_subsystem_controller,
                                        hvac_subsystem_controller_set_config_);
  GoogTempSetting_set_callbacks(
      temp_setting, NULL,
      (GoogTempSetting_Handlers){.set_config = temp_setting_set_config_});
  temp_setting_set_state_(GoogTempSetting_get_state(temp_setting), 9, 32);
  example_hvac_set_temp_setting(temp_setting, 20);
}

static IotaTraitCallbackStatus heat_subsystem_setconfig_(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_SetConfig_Params* params,
    GoogHvacSubsystemController_SetConfig_Results* result,
    GoogHvacSubsystemController_Errors* errors,
    void* user_data) {
  if (IOTA_MAP_GET(params, controller_mode) ==
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO) {
    multi_hvac_subsystem_controllers_set_(
        GoogHvacSubsystemController_CONTROLLER_MODE_AUTO,
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON) {
    *errors = GoogHvacSubsystemController_ERROR_INVALID_VALUE;
    return kIotaTraitCallbackStatusFailure;
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED) {
    example_hvac_set_controller_mode(
        self, GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);
  }
  display_subsystem_state_("Heat Subsystem",
                           GoogHvacSubsystemController_get_state(self));
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus fan_subsystem_setconfig_(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_SetConfig_Params* params,
    GoogHvacSubsystemController_SetConfig_Results* result,
    GoogHvacSubsystemController_Errors* errors,
    void* user_data) {
  if (IOTA_MAP_GET(params, controller_mode) ==
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO) {
    example_hvac_set_controller_mode(
        self, GoogHvacSubsystemController_CONTROLLER_MODE_AUTO);
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON) {
    GoogHvacSubsystemController_State* fan_subsystem_controller_state =
        GoogHvacSubsystemController_get_state(self);
    IOTA_MAP_SET(fan_subsystem_controller_state, subsystem_state,
                 GoogHvacSubsystemController_SUBSYSTEM_STATE_ON);
    example_hvac_set_controller_mode(
        self, GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON);
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED) {
    *errors = GoogHvacSubsystemController_ERROR_INVALID_VALUE;
    return kIotaTraitCallbackStatusFailure;
  }
  display_subsystem_state_("Fan Subsystem",
                           GoogHvacSubsystemController_get_state(self));
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus heat_cool_subsystem_setconfig_(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_SetConfig_Params* params,
    GoogHvacSubsystemController_SetConfig_Results* result,
    GoogHvacSubsystemController_Errors* errors,
    void* user_data) {
  if (IOTA_MAP_GET(params, controller_mode) ==
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO) {
    multi_hvac_subsystem_controllers_set_(
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
        GoogHvacSubsystemController_CONTROLLER_MODE_AUTO);
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON) {
    *errors = GoogHvacSubsystemController_ERROR_INVALID_VALUE;
    return kIotaTraitCallbackStatusFailure;
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED) {
    example_hvac_set_controller_mode(
        self, GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);
  }
  display_subsystem_state_("Heat Cool Subsystem",
                           GoogHvacSubsystemController_get_state(self));
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus cool_subsystem_setconfig_(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_SetConfig_Params* params,
    GoogHvacSubsystemController_SetConfig_Results* result,
    GoogHvacSubsystemController_Errors* errors,
    void* user_data) {
  if (IOTA_MAP_GET(params, controller_mode) ==
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO) {
    multi_hvac_subsystem_controllers_set_(
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
        GoogHvacSubsystemController_CONTROLLER_MODE_AUTO,
        GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON) {
    *errors = GoogHvacSubsystemController_ERROR_INVALID_VALUE;
    return kIotaTraitCallbackStatusFailure;
  } else if (IOTA_MAP_GET(params, controller_mode) ==
             GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED) {
    example_hvac_set_controller_mode(
        self, GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);
  }
  display_subsystem_state_("Cool Subsystem",
                           GoogHvacSubsystemController_get_state(self));
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus heat_setting_setconfig_(
    GoogTempSetting* self,
    GoogTempSetting_SetConfig_Params* params,
    GoogTempSetting_SetConfig_Results* result,
    GoogTempSetting_Errors* errors,
    void* user_data) {
  GoogTempSetting_State* temp_setting_state = GoogTempSetting_get_state(self);

  if (IOTA_MAP_GET(params, degrees_celsius) <
          IOTA_MAP_GET(temp_setting_state, minimum_degrees_celsius) ||
      IOTA_MAP_GET(temp_setting_state, maximum_degrees_celsius) <
          IOTA_MAP_GET(params, degrees_celsius)) {
    *errors = GoogTempSetting_ERROR_VALUE_OUT_OF_RANGE;
    return kIotaTraitCallbackStatusFailure;
  }
  example_hvac_set_temp_setting(self, IOTA_MAP_GET(params, degrees_celsius));

  multi_hvac_subsystem_controllers_set_(
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO,
      GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
      GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus heat_cool_setting_setconfig_(
    GoogTempRangeSetting* self,
    GoogTempRangeSetting_SetConfig_Params* params,
    GoogTempRangeSetting_SetConfig_Results* result,
    GoogTempRangeSetting_Errors* errors,
    void* user_data) {
  GoogTempRangeSetting_State* temp_range_setting_state =
      GoogTempRangeSetting_get_state(self);

  if (IOTA_MAP_GET(params, low_set_point_c) <
          IOTA_MAP_GET(temp_range_setting_state, minimum_low_set_point_c) ||
      IOTA_MAP_GET(temp_range_setting_state, maximum_low_set_point_c) <
          IOTA_MAP_GET(params, low_set_point_c) ||
      IOTA_MAP_GET(params, high_set_point_c) <
          IOTA_MAP_GET(temp_range_setting_state, minimum_high_set_point_c) ||
      IOTA_MAP_GET(temp_range_setting_state, maximum_high_set_point_c) <
          IOTA_MAP_GET(params, high_set_point_c) ||
      IOTA_MAP_GET(params, high_set_point_c) -
              IOTA_MAP_GET(params, low_set_point_c) <
          IOTA_MAP_GET(temp_range_setting_state, minimum_delta_c)) {
    *errors = GoogTempRangeSetting_ERROR_VALUE_OUT_OF_RANGE;
    return kIotaTraitCallbackStatusFailure;
  }
  IOTA_MAP_SET(temp_range_setting_state, low_set_point_c,
               IOTA_MAP_GET(params, low_set_point_c));
  IOTA_MAP_SET(temp_range_setting_state, high_set_point_c,
               IOTA_MAP_GET(params, high_set_point_c));

  multi_hvac_subsystem_controllers_set_(
      GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
      GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO);

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus cool_setting_setconfig_(
    GoogTempSetting* self,
    GoogTempSetting_SetConfig_Params* params,
    GoogTempSetting_SetConfig_Results* result,
    GoogTempSetting_Errors* errors,
    void* user_data) {
  GoogTempSetting_State* temp_setting_state = GoogTempSetting_get_state(self);

  if (IOTA_MAP_GET(params, degrees_celsius) <
          IOTA_MAP_GET(temp_setting_state, minimum_degrees_celsius) ||
      IOTA_MAP_GET(temp_setting_state, maximum_degrees_celsius) <
          IOTA_MAP_GET(params, degrees_celsius)) {
    *errors = GoogTempSetting_ERROR_VALUE_OUT_OF_RANGE;
    return kIotaTraitCallbackStatusFailure;
  }
  example_hvac_set_temp_setting(self, IOTA_MAP_GET(params, degrees_celsius));

  multi_hvac_subsystem_controllers_set_(
      GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED,
      GoogHvacSubsystemController_CONTROLLER_MODE_AUTO,
      GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED);

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus display_units_setconfig_(
    GoogTempUnitsSetting* self,
    GoogTempUnitsSetting_SetConfig_Params* params,
    GoogTempUnitsSetting_SetConfig_Results* result,
    GoogTempUnitsSetting_Errors* errors,
    void* user_data) {
  example_hvac_set_display_units(self, IOTA_MAP_GET(params, units));
  return kIotaTraitCallbackStatusSuccess;
}

void example_hvac_configure(GoogHvacControllerDevice* hvac,
                            IotaDaemon* daemon,
                            const char* name) {
  // Set default device configuration.
  GoogDevice* device_trait = GoogHvacControllerDevice_get_device(hvac);
  GoogDevice_set_callbacks(
      device_trait, daemon,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  IotaStatus status = iota_daemon_read_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  IOTA_MAP_SET_DEFAULT(device_state, name, name);
  IOTA_MAP_SET_DEFAULT(device_state, description, "Iota Example Hvac Device");

  IOTA_MAP_SET(device_state, hardware_id, "123456789");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version, "libiota " IOTA_VERSION_STRING);

  initialize_hvac_subsystem_controller_with_temp_setting_(
      GoogHvacControllerDevice_get_heat_subsystem(g_hvac),
      &heat_subsystem_setconfig_,
      GoogHvacControllerDevice_get_heat_setting(g_hvac),
      &heat_setting_setconfig_);

  initialize_hvac_subsystem_controller_with_temp_setting_(
      GoogHvacControllerDevice_get_cool_subsystem(g_hvac),
      &cool_subsystem_setconfig_,
      GoogHvacControllerDevice_get_cool_setting(g_hvac),
      &cool_setting_setconfig_);

  initialize_hvac_subsystem_controller_(
      GoogHvacControllerDevice_get_heat_cool_subsystem(g_hvac),
      &heat_cool_subsystem_setconfig_);

  GoogTempRangeSetting* heat_cool_setting =
      GoogHvacControllerDevice_get_heat_cool_setting(g_hvac);
  GoogTempRangeSetting_set_callbacks(
      heat_cool_setting, NULL,
      (GoogTempRangeSetting_Handlers){.set_config =
                                          &heat_cool_setting_setconfig_});
  GoogTempRangeSetting_State* heat_cool_setting_state =
      GoogTempRangeSetting_get_state(heat_cool_setting);
  IOTA_MAP_SET(heat_cool_setting_state, low_set_point_c, 15);
  IOTA_MAP_SET(heat_cool_setting_state, high_set_point_c, 25);
  IOTA_MAP_SET(heat_cool_setting_state, minimum_low_set_point_c, 9);
  IOTA_MAP_SET(heat_cool_setting_state, maximum_low_set_point_c, 32);
  IOTA_MAP_SET(heat_cool_setting_state, minimum_high_set_point_c, 9);
  IOTA_MAP_SET(heat_cool_setting_state, maximum_high_set_point_c, 32);
  IOTA_MAP_SET(heat_cool_setting_state, minimum_delta_c, 3);

  initialize_hvac_subsystem_controller_(
      GoogHvacControllerDevice_get_fan_subsystem(g_hvac),
      &fan_subsystem_setconfig_);

  GoogTempSensor* ambient_air_temperature =
      GoogHvacControllerDevice_get_ambient_air_temperature(g_hvac);
  GoogTempSensor_State* ambient_air_temperature_state =
      GoogTempSensor_get_state(ambient_air_temperature);
  IOTA_MAP_SET(ambient_air_temperature_state, degrees_celsius, 20);

  GoogHumiditySensor* ambient_air_humidity =
      GoogHvacControllerDevice_get_ambient_air_humidity(g_hvac);
  GoogHumiditySensor_State* ambient_air_humidity_state =
      GoogHumiditySensor_get_state(ambient_air_humidity);
  IOTA_MAP_SET(ambient_air_humidity_state, value, 0.5);

  GoogTempUnitsSetting* display_units =
      GoogHvacControllerDevice_get_display_units(g_hvac);
  GoogTempUnitsSetting_set_callbacks(
      display_units, NULL,
      (GoogTempUnitsSetting_Handlers){.set_config = &display_units_setconfig_});

  example_hvac_set_display_units(
      display_units, GoogTempUnitsSetting_TEMPERATURE_UNITS_CELSIUS);
}
