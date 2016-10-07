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

#include <ifaddrs.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <inttypes.h>
#include <errno.h>

#include "examples/common/utils.h"
#include "examples/host/framework/dev_framework.h"

#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/version.h"
#include "platform/host/daemon.h"

#include "iota/schema/interfaces/goog_television_device.h"

IotaDaemon* g_iota_daemon;
static GoogTelevisionDevice* g_television_;

bool is_power_switch_on_(GoogTelevisionDevice* tv) {
  GoogOnOff* power_switch = GoogTelevisionDevice_get_power_switch(tv);
  return IOTA_MAP_GET(GoogOnOff_get_state(power_switch), state) ==
      GoogOnOff_ON_OFF_STATE_ON;
}

/**
 * This callback is invoked when the goog.Device.SetConfig command is called.
 */
static IotaTraitCallbackStatus device_setconfig_(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* error,
    void* user_data) {
  GoogDevice_State* device_state = GoogDevice_get_state(self);
  IOTA_MAP_COPY_IF(params, device_state, name);
  IOTA_MAP_COPY_IF(params, device_state, location);
  IOTA_MAP_COPY_IF(params, device_state, description);

  IotaStatus status =
      iota_daemon_write_device_state(g_iota_daemon, device_state);
  if (!is_iota_status_success(status)) {
    printf("Error saving device state: %d\n", status);
  }

  return kIotaTraitCallbackStatusSuccess;
}

/**
 * This callback is invoked when the goog.OnOff.SetConfig command is
 * called.
 */
static IotaTraitCallbackStatus power_switch_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* error,
    void* user_data) {

  GoogOnOff_State* power_switch_state = GoogOnOff_get_state(self);
  IOTA_MAP_COPY_IF(params, power_switch_state, state);

  return kIotaTraitCallbackStatusSuccess;
}

/**
 * This callback is invoked when the goog.VolumeSetting.SetConfig command is
 * called.
 */
static IotaTraitCallbackStatus volume_setting_setconfig_(
    GoogVolumeSetting* self,
    GoogVolumeSetting_SetConfig_Params* params,
    GoogVolumeSetting_SetConfig_Results* result,
    GoogVolumeSetting_Errors* error,
    void* user_data) {

  if (!is_power_switch_on_((GoogTelevisionDevice*)user_data)) {
    *error = GoogVolumeSetting_ERROR_INVALID_STATE;
    return kIotaTraitCallbackStatusFailure;
  }

  GoogVolumeSetting_State* volume_state = GoogVolumeSetting_get_state(self);
  IOTA_MAP_COPY_IF(params, volume_state, muted);

  if (IOTA_MAP_HAS(params, volume)) {
    int new_volume = IOTA_MAP_GET(params, volume);
    IOTA_MAP_COPY_IF(params, volume_state, volume);
    if (new_volume > 0) {
      // If the volume is set to a non-zero value, unmute.
      IOTA_MAP_SET(volume_state, muted, false);
    }
  }

  return kIotaTraitCallbackStatusSuccess;
}

/**
 * This callback is invoked when the GoogTelevisionDevice.input_list.SetConfig
 * command is called.
 */
static IotaTraitCallbackStatus video_inputs_setconfig_(
    GoogVideoInputs* self,
    GoogVideoInputs_SetConfig_Params* params,
    GoogVideoInputs_SetConfig_Results* result,
    GoogVideoInputs_Errors* error,
    void* user_data) {

  // If the TV is off, this SetConfig call should fail.
  if (!is_power_switch_on_((GoogTelevisionDevice*)user_data)) {
    *error = GoogVideoInputs_ERROR_INVALID_STATE;
    return kIotaTraitCallbackStatusFailure;
  }

  // The current State of our GoogTelevisionDevice.video_inputs component.
  GoogVideoInputs_State* video_inputs_state = GoogVideoInputs_get_state(self);

  // The state of GoogTelevisionDevice.video_inputs.input_list.
  GoogVideoInputs_InputState_Array* input_state_list =
      IOTA_MAP_GET(video_inputs_state, input_list);

  if (IOTA_MAP_HAS(params, input_list)) {
    // Copy the labels into the input_state_list.
    GoogVideoInputs_InputConfig_Array* input_config_list =
        IOTA_MAP_GET(params, input_list);

    for (uint32_t i = 0; i < input_config_list->count; i++) {
      uint32_t array_index = IOTA_MAP_GET(input_config_list->items[i],
                                          array_index);
      if (array_index >= input_state_list->count) {
        // If the array_index of this config struct is out of bounds, throw
        // an error.
        *error = GoogVideoInputs_ERROR_VALUE_OUT_OF_RANGE;
        return kIotaTraitCallbackStatusFailure;
      }

      if (!IOTA_MAP_GET(input_state_list->items[array_index],
                        supports_label_writes)) {
        *error = GoogVideoInputs_ERROR_INVALID_STATE;
        return kIotaTraitCallbackStatusFailure;
      }

      IOTA_MAP_COPY_IF(input_config_list->items[i],
                       input_state_list->items[array_index],
                       label);
    }
  }

  if (IOTA_MAP_HAS(params, current_input)) {
    // Copy the current_input param to the video_inputs_state, if it's
    // present and valid.
    uint32_t current_input = IOTA_MAP_GET(params, current_input);
    if (current_input >= input_state_list->count) {
      *error = GoogVideoInputs_ERROR_VALUE_OUT_OF_RANGE;
      return kIotaTraitCallbackStatusFailure;
    }

    IOTA_MAP_COPY_IF(params, video_inputs_state, current_input);
  }

  return kIotaTraitCallbackStatusSuccess;
}

static IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  // Create a new goog.TelevisionDevice interface.
  g_television_ = GoogTelevisionDevice_create(
      GoogTelevisionDevice_WITH_VIDEO_INPUTS);

  // Wire up the goog.TelevisionDevice.device command handlers.
  GoogDevice* device_trait = GoogTelevisionDevice_get_device(g_television_);
  GoogDevice_set_callbacks(
      device_trait, g_television_,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  // Set the default goog.TelevisionDevice.device state for read-write values.
  // (Read only values are set below.)
  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  IOTA_MAP_SET_DEFAULT(device_state, name, "GOOG Television");
  IOTA_MAP_SET_DEFAULT(device_state, description, "Example libiota television");

  // Wire up the goog.TelevisionDevice.power_switch command handlers.
  GoogOnOff* power_switch = GoogTelevisionDevice_get_power_switch(
      g_television_);
  GoogOnOff_set_callbacks(
      power_switch, g_television_,
      (GoogOnOff_Handlers){.set_config = &power_switch_setconfig_});
  GoogOnOff_State* power_switch_state = GoogOnOff_get_state(power_switch);
  IOTA_MAP_SET(power_switch_state, state, GoogOnOff_ON_OFF_STATE_ON);

  // Wire up the goog.TelevisionDevice.volume_setting command handlers.
  GoogVolumeSetting* volume_setting = GoogTelevisionDevice_get_volume_setting(
      g_television_);
  GoogVolumeSetting_set_callbacks(
      volume_setting, g_television_,
      (GoogVolumeSetting_Handlers){.set_config = &volume_setting_setconfig_});

  // Set the default goog.TelevisionDevice.volume_setting state.
  GoogVolumeSetting_State* volume_state = GoogVolumeSetting_get_state(
      volume_setting);
  IOTA_MAP_SET(volume_state, volume, 80);
  IOTA_MAP_SET(volume_state, muted, false);

  // Wire up the goog.TelevisionDevice.video_inputs command handlers.
  GoogVideoInputs* video_inputs =
      GoogTelevisionDevice_get_video_inputs(g_television_);
  GoogVideoInputs_set_callbacks(
      video_inputs, g_television_, (GoogVideoInputs_Handlers){
        .set_config = &video_inputs_setconfig_});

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
    return kIotaDeviceKindUnknown;
  }

  for (int i = 0; i < inputs_count; i++) {
    const GoogVideoInputs_InputState_Data* cur_input = &inputs[i];
    char label[50];
    snprintf(label, sizeof(label),
             "%s_%d",
             GoogVideoInputs_InputType_value_to_str(cur_input->type),
             cur_input->type_index);
    IOTA_MAP_SET(input_array->items[i], supports_label_writes, true);
    IOTA_MAP_SET(input_array->items[i], type, cur_input->type);
    IOTA_MAP_SET(input_array->items[i], type_index, cur_input->type_index);
    IOTA_MAP_SET(input_array->items[i], label, label);
  }

  // Default current input is Input 1.
  IOTA_MAP_SET(video_inputs_state, current_input, 1);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_television_, (IotaModelManifestId){"ARAAA"});

  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogTelevisionDevice_destroy(g_television_);
    return NULL;
  }

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };
  g_iota_daemon = host_iota_daemon_create(
      iota_device, "television",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys});

  // Read our saved device settings from storage.
  IotaStatus status =
      iota_daemon_read_device_state(g_iota_daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  // Set fixed hardware values.  We set these *after* restoring the device
  // state from storage, overwriting any values from previous runs.
  IOTA_MAP_SET(device_state, hardware_id, "libiota sample television device");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version, "libiota " IOTA_VERSION_STRING);

  return g_iota_daemon;
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.");
  HostIotaFrameworkConfig config = (HostIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = NULL,
              .num_commands = 0,
              .builder = create_daemon_,
          },
      .argc = argc,
      .argv = argv,
      .user_data = NULL,
  };
  host_iota_dev_framework_init(&config);

  // Wait until handled signal arrives. The daemon is running on a separate
  // thread at this point and any additional application code can execute.
  pause();
  host_iota_daemon_stop_and_destroy(g_iota_daemon);
  return 0;
}
