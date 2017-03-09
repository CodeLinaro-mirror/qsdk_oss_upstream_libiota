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

#include "examples/common/devices/television_traits.h"

#include <stdio.h>
#include <inttypes.h>
#include "iota/log.h"
#include "iota/provider/daemon.h"
#include "iota/status.h"
#include "iota/version.h"

extern GoogTelevisionDevice* g_television;

IotaTraitCallbackStatus television_device_trait_setconfig(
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
    IOTA_LOG_ERROR("Error saving device state: %d\n", status);
  } else {
    if (IOTA_MAP_HAS(params, name)) {
      IOTA_LOG_TEST("Device Name set to %s", IOTA_MAP_GET(params, name));
    }
    if (IOTA_MAP_HAS(params, location)) {
      IOTA_LOG_TEST("Device Location set to %s",
                    IOTA_MAP_GET(params, location));
    }
    if (IOTA_MAP_HAS(params, description)) {
      IOTA_LOG_TEST("Device Description set to %s",
                    IOTA_MAP_GET(params, description));
    }
  }
  return kIotaTraitCallbackStatusSuccess;
}

bool is_power_switch_on_(GoogTelevisionDevice* self) {
  GoogOnOff* power_switch = GoogTelevisionDevice_get_power_switch(self);
  return IOTA_MAP_GET(GoogOnOff_get_state(power_switch), state) ==
         GoogOnOff_ON_OFF_STATE_ON;
}

IotaTraitCallbackStatus television_on_off_trait_setconfig(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  GoogOnOff_State* power_switch_state = GoogOnOff_get_state(self);
  IOTA_MAP_COPY_IF(params, power_switch_state, state);
  IOTA_LOG_TEST(
      "turning television %s",
      (IOTA_MAP_GET(power_switch_state, state) == GoogOnOff_ON_OFF_STATE_ON
           ? "on"
           : "off"));

  return kIotaTraitCallbackStatusSuccess;
}

IotaTraitCallbackStatus television_volume_setting_trait_setconfig(
    GoogVolumeSetting* self,
    GoogVolumeSetting_SetConfig_Params* params,
    GoogVolumeSetting_SetConfig_Results* result,
    GoogVolumeSetting_Errors* error,
    void* user_data) {
  if (!is_power_switch_on_(g_television)) {
    *error = GoogVolumeSetting_ERROR_INVALID_STATE;
    return kIotaTraitCallbackStatusFailure;
  }

  GoogVolumeSetting_State* volume_state = GoogVolumeSetting_get_state(self);
  IOTA_MAP_COPY_IF(params, volume_state, muted);
  IOTA_LOG_TEST("setting mute %s", IOTA_MAP_GET(params, muted) ? "on" : "off");

  if (IOTA_MAP_HAS(params, volume)) {
    int new_volume = IOTA_MAP_GET(params, volume);
    IOTA_MAP_SET(volume_state, volume, new_volume);
    IOTA_LOG_TEST("setting television volume to %d", new_volume);
    if (new_volume > 0) {
      // If the volume is set to a non-zero value, unmute.
      IOTA_MAP_SET(volume_state, muted, false);
      IOTA_LOG_INFO("volume is greater than zero, turning off mute");
    }
  }

  return kIotaTraitCallbackStatusSuccess;
}

IotaTraitCallbackStatus television_video_inputs_trait_setconfig(
    GoogVideoInputs* self,
    GoogVideoInputs_SetConfig_Params* params,
    GoogVideoInputs_SetConfig_Results* result,
    GoogVideoInputs_Errors* error,
    void* user_data) {
  if (!is_power_switch_on_(g_television)) {
    *error = GoogVideoInputs_ERROR_INVALID_STATE;
    return kIotaTraitCallbackStatusFailure;
  }

  GoogVideoInputs_State* video_inputs_state = GoogVideoInputs_get_state(self);

  GoogVideoInputs_InputState_Array* input_state_list =
      IOTA_MAP_GET(video_inputs_state, input_list);

  if (IOTA_MAP_HAS(params, input_list)) {
    // Copy the labels into the input_state_list.
    GoogVideoInputs_InputConfig_Array* input_config_list =
        IOTA_MAP_GET(params, input_list);

    // Check all constraints first to make it work in an atomic way.
    for (uint32_t i = 0; i < input_config_list->count; i++) {
      uint32_t array_index =
          IOTA_MAP_GET(input_config_list->items[i], array_index);
      if (array_index >= input_state_list->count) {
        IOTA_LOG_ERROR("Invalid videoInput index (index=%" PRIu32 ")",
                       array_index);
        *error = GoogVideoInputs_ERROR_VALUE_OUT_OF_RANGE;
        return kIotaTraitCallbackStatusFailure;
      }

      if (!IOTA_MAP_GET(input_state_list->items[array_index],
                        supports_label_writes)) {
        IOTA_LOG_ERROR("LabelWrite is not supported (index=%" PRIu32 ")",
                       array_index);
        *error = GoogVideoInputs_ERROR_INVALID_STATE;
        return kIotaTraitCallbackStatusFailure;
      }
    }

    // Apply changes
    for (uint32_t i = 0; i < input_config_list->count; i++) {
      uint32_t array_index =
          IOTA_MAP_GET(input_config_list->items[i], array_index);
      IOTA_MAP_COPY_IF(input_config_list->items[i],
                       input_state_list->items[array_index], label);
    }
    IOTA_LOG_INFO("setting input list");
  }

  if (IOTA_MAP_HAS(params, current_input)) {
    // Copy the current_input param to the video_inputs_state, if it's
    // present and valid.
    uint32_t current_input = IOTA_MAP_GET(params, current_input);
    if (current_input >= input_state_list->count) {
      IOTA_LOG_ERROR("CurrentInput is out of range (index=%" PRIu32 ")",
                     current_input);
      *error = GoogVideoInputs_ERROR_VALUE_OUT_OF_RANGE;
      return kIotaTraitCallbackStatusFailure;
    }

    IOTA_MAP_COPY_IF(params, video_inputs_state, current_input);
    IOTA_LOG_TEST("setting current input to %" PRIu32, current_input);
  }

  return kIotaTraitCallbackStatusSuccess;
}
