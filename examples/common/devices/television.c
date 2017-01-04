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

#include "examples/common/devices/television.h"
#include "examples/common/devices/television_traits.h"

#include <stdio.h>
#include <inttypes.h>
#include "iota/log.h"
#include "iota/provider/daemon.h"
#include "iota/status.h"
#include "iota/version.h"

extern IotaDaemon* g_iota_daemon;
extern GoogTelevisionDevice* g_television;

/**
 * Set default values for the traits and call the set_state method to let the
 * application callback take action based on it. Doing this would ensure that
 * traits are set with default values even when application callback method
 * fails.
 */
void example_television_configure(GoogTelevisionDevice* television,
                                  IotaDaemon* daemon,
                                  const char* name) {
  // Wire up the goog.TelevisionDevice.device command handlers.
  GoogDevice* device_trait = GoogTelevisionDevice_get_device(television);
  GoogDevice_set_callbacks(
      device_trait, g_iota_daemon,
      (GoogDevice_Handlers){.set_config = &television_device_trait_setconfig});

  // Set the default goog.TelevisionDevice.device state for read-write values.
  // (Read only values are set below.)
  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  IOTA_MAP_SET_DEFAULT(device_state, name, name);
  IOTA_MAP_SET_DEFAULT(device_state, description,
                       "Iota Example Television Device");

  // Read our saved device settings from storage.
  IotaStatus status =
      iota_daemon_read_device_state(g_iota_daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  // Set fixed hardware values.  We set these *after* restoring the device
  // state from storage, overwriting any values from previous runs.
  IOTA_MAP_SET(device_state, hardware_id, "123456789");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version, "libiota " IOTA_VERSION_STRING);

  // Wire up the goog.TelevisionDevice.power_switch command handlers.
  GoogOnOff* power_switch = GoogTelevisionDevice_get_power_switch(
      television);
  GoogOnOff_set_callbacks(
      power_switch, g_iota_daemon,
      (GoogOnOff_Handlers){.set_config = &television_on_off_trait_setconfig});
  GoogOnOff_State* power_switch_state = GoogOnOff_get_state(power_switch);
  IOTA_MAP_SET(power_switch_state, state, GoogOnOff_ON_OFF_STATE_ON);

  // Wire up the goog.TelevisionDevice.volume_setting command handlers.
  GoogVolumeSetting* volume_setting = GoogTelevisionDevice_get_volume_setting(
      television);
  GoogVolumeSetting_set_callbacks(
      volume_setting, g_iota_daemon,
      (GoogVolumeSetting_Handlers){.set_config = &television_volume_setting_trait_setconfig});

  // Set the default goog.TelevisionDevice.volume_setting state.
  GoogVolumeSetting_State* volume_state = GoogVolumeSetting_get_state(
      volume_setting);
  IOTA_MAP_SET(volume_state, volume, 80);
  IOTA_MAP_SET(volume_state, muted, false);

  // Wire up the goog.TelevisionDevice.video_inputs command handlers.
  GoogVideoInputs* video_inputs =
      GoogTelevisionDevice_get_video_inputs(television);
  GoogVideoInputs_set_callbacks(
      video_inputs, g_iota_daemon, (GoogVideoInputs_Handlers){
        .set_config = &television_video_inputs_trait_setconfig});
  // Set the default goog.TelevisionDevice.video_inputs state.
  GoogVideoInputs_State* video_inputs_state =
      GoogVideoInputs_get_state(video_inputs);
  GoogVideoInputs_InputState_Array* input_array =
      IOTA_MAP_GET(video_inputs_state, input_list);

  GoogVideoInputs_InputState_Data inputs[] = {
    {.type = GoogVideoInputs_INPUT_TYPE_TUNER, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_TUNER, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_HDMI, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_HDMI, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_COMPONENT, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_COMPONENT, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_COMPOSITE, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_COMPOSITE, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_DVI, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_DVI, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_RGB, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_RGB, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_SVIDEO, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_SVIDEO, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_USB, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_USB, .type_index = 2},
    {.type = GoogVideoInputs_INPUT_TYPE_OTHER, .type_index = 1},
    {.type = GoogVideoInputs_INPUT_TYPE_OTHER, .type_index = 2},
  };

  int inputs_count = (int)(sizeof(inputs) / sizeof(inputs[0]));
  if (GoogVideoInputs_InputState_Array_resize(input_array, inputs_count) !=
      kIotaStatusSuccess) {
    IOTA_LOG_ERROR("Failed in GoogVideoInputs_InputState_Array_resize");
  }

  for (int i = 0; i < inputs_count; i++) {
    const GoogVideoInputs_InputState_Data* cur_input = &inputs[i];
    char label[50];
    snprintf(label, sizeof(label),
             "%s_%"PRIu32,
             GoogVideoInputs_InputType_value_to_str(cur_input->type),
             cur_input->type_index);
    IOTA_MAP_SET(input_array->items[i], supports_label_writes, true);
    IOTA_MAP_SET(input_array->items[i], type, cur_input->type);
    IOTA_MAP_SET(input_array->items[i], type_index, cur_input->type_index);
    IOTA_MAP_SET(input_array->items[i], label, label);
  }

  // Default current input is Input 1.
  IOTA_MAP_SET(video_inputs_state, current_input, 1);
}
