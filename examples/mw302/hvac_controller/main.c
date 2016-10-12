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

#include <app_framework.h>
#include <cli.h>
#include <wm_os.h>
#include <wmstdio.h>

#include "examples/mw302/common/dev_framework.h"
#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/provider/log.h"
#include "iota/schema/interfaces/goog_hvac_controller_device.h"
#include "iota/schema/traits/goog_device.h"
#include "iota/version.h"
#include "platform/mw302/daemon.h"
#include "platform/mw302/mw_log.h"

static GoogHvacControllerDevice* g_hvac_ = NULL;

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

  IotaStatus status =
      iota_daemon_write_device_state(g_iota_daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Error saving device state: %d\n", status);
  }

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus hvac_subsystem_setconfig_(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_SetConfig_Params* params,
    GoogHvacSubsystemController_SetConfig_Results* result,
    GoogHvacSubsystemController_Errors* errors,
    void* user_data) {
  GoogHvacSubsystemController_State* subsystem_state =
      GoogHvacSubsystemController_get_state(self);
  IOTA_MAP_COPY_IF(params, subsystem_state, controller_mode);

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus temp_unit_setting_setconfig_(
    GoogTempUnitsSetting* self,
    GoogTempUnitsSetting_SetConfig_Params* params,
    GoogTempUnitsSetting_SetConfig_Results* result,
    GoogTempUnitsSetting_Errors* errors,
    void* user_data) {
  GoogTempUnitsSetting_State* state = GoogTempUnitsSetting_get_state(self);
  IOTA_MAP_COPY_IF(params, state, units);

  return kIotaTraitCallbackStatusSuccess;
}

// Set the default subsystem state to auto and off and register handlers.
void set_subsystem_default_state_(GoogHvacSubsystemController* subsystem) {
  GoogHvacSubsystemController_State* system_state =
      GoogHvacSubsystemController_get_state(subsystem);
  IOTA_MAP_SET(system_state, controller_mode,
               GoogHvacSubsystemController_CONTROLLER_MODE_AUTO);
  IOTA_MAP_SET(system_state, subsystem_state,
               GoogHvacSubsystemController_SUBSYSTEM_STATE_OFF);
  IOTA_MAP_SET(system_state, supports_mode_always_on, true);
  IOTA_MAP_SET(system_state, supports_mode_auto, true);
  IOTA_MAP_SET(system_state, supports_mode_disabled, true);
  GoogHvacSubsystemController_set_callbacks(
      subsystem, NULL, (GoogHvacSubsystemController_Handlers){
                           .set_config = &hvac_subsystem_setconfig_,
                       });
}

void set_temp_setting_default_state(GoogTempSetting* temp_setting) {
  if (temp_setting) {
    GoogTempSetting_State* temp_setting_state =
        GoogTempSetting_get_state(temp_setting);

    IOTA_MAP_SET(temp_setting_state, degrees_celsius, 25.0);
    IOTA_MAP_SET(temp_setting_state, minimum_degrees_celsius, 29.5);
    IOTA_MAP_SET(temp_setting_state, maximum_degrees_celsius, 32.0);
  }
}

void set_temp_range_setting_default_state(
    GoogTempRangeSetting* temp_range_setting) {
  if (temp_range_setting) {
    GoogTempRangeSetting_State* temp_range_setting_state =
        GoogTempRangeSetting_get_state(temp_range_setting);

    IOTA_MAP_SET(temp_range_setting_state, low_set_point_c, 25.0);
    IOTA_MAP_SET(temp_range_setting_state, high_set_point_c, 29.5);
  }
}

IotaDaemon* create_daemon_() {
  g_hvac_ = GoogHvacControllerDevice_create(
      GoogHvacControllerDevice_WITH_HEAT_COOL_SUBSYSTEM |
      GoogHvacControllerDevice_WITH_HEAT_COOL_SETTING |
      GoogHvacControllerDevice_WITH_AMBIENT_AIR_TEMPERATURE |
      GoogHvacControllerDevice_WITH_AMBIENT_AIR_HUMIDITY |
      GoogHvacControllerDevice_WITH_DISPLAY_UNITS |
      GoogHvacControllerDevice_WITH_HEAT_SUBSYSTEM |
      GoogHvacControllerDevice_WITH_COOL_SUBSYSTEM |
      GoogHvacControllerDevice_WITH_HEAT_SETTING |
      GoogHvacControllerDevice_WITH_COOL_SETTING |
      GoogHvacControllerDevice_WITH_FAN_SUBSYSTEM);

  // Set the device callback.
  GoogDevice* device_trait = GoogHvacControllerDevice_get_device(g_hvac_);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  // Set subsystem default state and handlers.
  set_subsystem_default_state_(
      GoogHvacControllerDevice_get_heat_cool_subsystem(g_hvac_));
  set_subsystem_default_state_(
      GoogHvacControllerDevice_get_heat_subsystem(g_hvac_));
  set_subsystem_default_state_(
      GoogHvacControllerDevice_get_cool_subsystem(g_hvac_));
  set_subsystem_default_state_(
      GoogHvacControllerDevice_get_fan_subsystem(g_hvac_));

  // Set the units to fahrenheit and add a config handler.
  GoogTempUnitsSetting* temp_unit_setting =
      GoogHvacControllerDevice_get_display_units(g_hvac_);
  GoogTempUnitsSetting_State* temp_unit_setting_state =
      GoogTempUnitsSetting_get_state(temp_unit_setting);
  IOTA_MAP_SET(temp_unit_setting_state, units,
               GoogTempUnitsSetting_TEMPERATURE_UNITS_FAHRENHEIT);
  GoogTempUnitsSetting_set_callbacks(
      temp_unit_setting, NULL, (GoogTempUnitsSetting_Handlers){
                                   .set_config = temp_unit_setting_setconfig_,
                               });

  // Set default values for setting controllers.
  set_temp_setting_default_state(
      GoogHvacControllerDevice_get_heat_setting(g_hvac_));
  set_temp_setting_default_state(
      GoogHvacControllerDevice_get_cool_setting(g_hvac_));
  set_temp_range_setting_default_state(
      GoogHvacControllerDevice_get_heat_cool_setting(g_hvac_));

  GoogTempSensor* ambient_temp =
      GoogHvacControllerDevice_get_ambient_air_temperature(g_hvac_);
  GoogTempSensor_State* ambient_temp_state =
      GoogTempSensor_get_state(ambient_temp);
  IOTA_MAP_SET(ambient_temp_state, degrees_celsius, 10.0);

  GoogHumiditySensor* ambient_humidity =
      GoogHvacControllerDevice_get_ambient_air_humidity(g_hvac_);
  GoogHumiditySensor_State* ambient_humidity_state =
      GoogHumiditySensor_get_state(ambient_humidity);
  IOTA_MAP_SET(ambient_humidity_state, value, 0.5);

  // Add other defaults/handlers to other traits as appropriate.

  // A hvac device must have a model manifest id prefix of AH.
  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_hvac_, (IotaModelManifestId){"AHAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogHvacControllerDevice_destroy(g_hvac_);
    return NULL;
  }

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  g_iota_daemon = mw_iota_daemon_create(iota_device, "hvac", &oauth2_keys);

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  IotaStatus status =
      iota_daemon_read_device_state(g_iota_daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  IOTA_MAP_SET_DEFAULT(device_state, name, "SAL");
  IOTA_MAP_SET_DEFAULT(device_state, description, "SAL 9000");

  IOTA_MAP_SET(device_state, hardware_id, "SAL 9000 v1.0");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version,
               "Example Hvac v95, libiota " IOTA_VERSION_STRING);

  return g_iota_daemon;
}

int main(void) {
  int rv = wmstdio_init(UART0_ID, 0);
  if (rv < 0) {
    IOTA_LOG_ERROR("wmstdio_init failed: %d", rv);
    return rv;
  }
  iota_set_log_function(&mw_iota_log);

  cli_init();
  mw_iota_dev_framework_init();

  rv = wmtime_init();
  if (rv < 0) {
    IOTA_LOG_ERROR("wmtime_init failed: %d", rv);
    return rv;
  }

  IOTA_LOG_INFO("Iota Hvac: application started");

  mw_iota_daemon_create_and_run(create_daemon_);
  mw_iota_daemon_set_connected(g_iota_daemon, is_mw_iota_dev_connected);

  // A busy loop for the example. The daemon is running on a separate thread at
  // this point and any additional application code can execute.
  while (1) {
    /* Sleep 10 seconds */
    os_thread_sleep(os_msec_to_ticks(10000));
  }
  return 0;
}
