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

#include "examples/common/devices/wall_switch.h"
#include "examples/common/devices/wall_switch_traits.h"

#include "iota/log.h"
#include "iota/provider/daemon.h"
#include "iota/status.h"
#include "iota/version.h"

extern IotaDaemon* g_iota_daemon;
extern GoogWallSwitchDevice* g_wall_switch;

/**
 * Set default values for the traits and call the set_state method to let the
 * application callback take action based on it. Doing this would ensure that
 * traits are set with default values even when application callback method
 * fails.
 */
void example_wall_switch_configure(GoogWallSwitchDevice* wall_switch,
                                   IotaDaemon* daemon,
                                   const char* name) {
  // Set default device configuration.
  GoogDevice* device_trait = GoogWallSwitchDevice_get_device(wall_switch);
  GoogDevice_set_callbacks(
      device_trait, daemon,
      (GoogDevice_Handlers){.set_config = &wall_switch_device_trait_setconfig});

  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  IotaStatus status = iota_daemon_read_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  IOTA_MAP_SET_DEFAULT(device_state, name, name);
  IOTA_MAP_SET_DEFAULT(device_state, description,
                       "Iota Example Wall Switch Device");

  IOTA_MAP_SET(device_state, hardware_id, "123456789");
  IOTA_MAP_SET(device_state, serial_number, "1");
  // The firmware version should start with your version number and end with
  // 'libiota IOTA_VERSION_STRING' as shown below.
  IOTA_MAP_SET(device_state, firmware_version, "libiota " IOTA_VERSION_STRING);

  // Set default power switch configuration.
  GoogOnOff* onoff_trait = GoogWallSwitchDevice_get_power_switch(wall_switch);
  GoogOnOff_set_callbacks(
      onoff_trait, daemon,
      (GoogOnOff_Handlers){.set_config = &wall_switch_on_off_trait_setconfig});
  wall_switch_on_off_trait_set_state(onoff_trait, GoogOnOff_ON_OFF_STATE_ON);
  IOTA_MAP_SET_DEFAULT(GoogOnOff_get_state(onoff_trait), state,
                       GoogOnOff_ON_OFF_STATE_ON);

  // Set default brightness configuration, if it exists.
  GoogBrightness* brightness_trait =
      GoogWallSwitchDevice_get_dimmer(wall_switch);
  if (brightness_trait) {
    GoogBrightness_set_callbacks(
        brightness_trait, daemon,
        (GoogBrightness_Handlers){.set_config =
                                      &wall_switch_brightness_trait_setconfig});
    wall_switch_brightness_trait_set_state(brightness_trait, 0.5);
    IOTA_MAP_SET_DEFAULT(GoogBrightness_get_state(brightness_trait), brightness,
                         0.5);
  }
}
