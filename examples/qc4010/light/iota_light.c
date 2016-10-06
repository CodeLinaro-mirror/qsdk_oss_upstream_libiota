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

#include "examples/qc4010/common/dev_framework.h"

#include "iota/alloc.h"
#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/schema/traits/goog_device.h"
#include "iota/schema/interfaces/goog_light_device.h"
#include "iota/version.h"

#include "platform/qc4010/daemon.h"

#include "base.h"
#include "qcom_cli.h"
#include "qcom_system.h"
#include "targaddrs.h"

#include "threadx/tx_api.h"

static GoogLightDevice* g_light_ = NULL;

// Iota light specific CLI commands and handlers.
static A_INT32 cli_update_power_switch_(A_INT32 argc, A_CHAR* argv[]);

console_cmd_t iota_light_cli_commands[] = {
    {.name = (A_CHAR*)"iota-update-power-switch",
     .description =
         (A_CHAR*)"iota-update-power_switch <\"on\"/\"off\">: change the "
                  "power switch state to on or off",
     .execute = cli_update_power_switch_},
};

/** Sets the on off trait state. */
static void set_power_switch_(GoogOnOff_OnOffState on_off_state) {
  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");

  IOTA_LOG_INFO("turning light %s",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));

  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  IOTA_MAP_SET(GoogOnOff_get_state(power_switch), state, on_off_state);
}

/** Shows brightness value as a historgram with 10 levels */
static void show_brightness_histogram_(float brightness) {
  static const int kSteps = 10;
  char histogram[kSteps + 1];

  size_t max_step = brightness * (kSteps + 1);
  if (max_step > kSteps) {
    max_step = kSteps;
  }
  for (int i = 0; i < kSteps; ++i) {
    histogram[i] = (i < max_step ? '*' : ' ');
  }
  histogram[kSteps] = '\0';

  IOTA_LOG_INFO("Bright: |%s|", histogram);
}

/** Sets the brightness level */
static void dimmer_set_state_(float brightness_value) {
  show_brightness_histogram_(brightness_value);

  GoogBrightness* brightness_trait = GoogLightDevice_get_dimmer(g_light_);
  IOTA_MAP_SET(GoogBrightness_get_state(brightness_trait), brightness,
               brightness_value);

  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_OnOffState on_off_state =
      IOTA_MAP_GET(GoogOnOff_get_state(power_switch), state);

  if (brightness_value == 0 && on_off_state == GoogOnOff_ON_OFF_STATE_ON) {
    IOTA_LOG_DEBUG("Brightness is zero, turning light off.");
    set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);
  } else if (brightness_value != 0 &&
             on_off_state == GoogOnOff_ON_OFF_STATE_OFF) {
    IOTA_LOG_DEBUG("Brightness is non-zero, turning light on.");
    set_power_switch_(GoogOnOff_ON_OFF_STATE_ON);
  }
}

/**
 * Handles the GoogDevice.SetConfig trait callback. The libiota framework
 * handles all serialization and deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 * @param user_data is the callers context.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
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

  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;
  IotaStatus status = iota_daemon_write_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Error saving device state: %d\n", status);
  }

  return kIotaTraitCallbackStatusSuccess;
}

/**
 * Handles the GoogOnOff.SetConfig trait callback.  The libiota framework
 * handles all serialization and deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, state)) {
    IOTA_LOG_WARN("OnOff SetConfig missing state");
    return kIotaTraitCallbackStatusSuccess;
  }

  set_power_switch_(IOTA_MAP_GET(params, state));
  return kIotaTraitCallbackStatusSuccess;
}

/**
 * Handles the GoogBrightness.SetConfig trait callback.  The
 * libiota framework handles all serialization and
 * deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
static IotaTraitCallbackStatus dimmer_setconfig_(
    GoogBrightness* self,
    GoogBrightness_SetConfig_Params* params,
    GoogBrightness_SetConfig_Results* result,
    GoogBrightness_Errors* errors,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, brightness)) {
    IOTA_LOG_WARN("Dimmer SetConfig missing brightness");
    return kIotaTraitCallbackStatusSuccess;
  }

  dimmer_set_state_(IOTA_MAP_GET(params, brightness));
  return kIotaTraitCallbackStatusSuccess;
}

static QcIotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  g_light_ = GoogLightDevice_create(GoogLightDevice_WITH_DIMMER);

  GoogDevice* device_trait = GoogLightDevice_get_device(g_light_);
  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogBrightness* dimmer = GoogLightDevice_get_dimmer(g_light_);
  GoogBrightness_set_callbacks(
      dimmer, NULL,
      (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});
  dimmer_set_state_(0.5);  // Set default brightness to 0.5.

  GoogOnOff* on_off = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_set_callbacks(
      on_off, NULL, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);

  // A light device must have a model manifest id prefix of AI.
  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light_, (IotaModelManifestId){"AIAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogLightDevice_destroy(g_light_);
    return NULL;
  }

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  // TODO(awolter): OEM code should not directly assign the daemon.
  // Instead, the daemon thread should callback to the main thread
  // once it is finished initializing.
  g_qc_iota_daemon = qc_iota_daemon_create(iota_device, "light", &oauth2_keys);

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;
  IotaStatus status = is_iota_status_success(
      iota_daemon_read_device_state(daemon, device_state));
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to restore device state: %i", status);
  }

  // Set defaults for read-write values.
  IOTA_MAP_SET_DEFAULT(device_state, name, "QAL");
  IOTA_MAP_SET_DEFAULT(device_state, description, "QAL 9000");

  // Set fixed hardware values.
  IOTA_MAP_SET(device_state, hardware_id, "QAL 9000 v1.0");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version,
               "Example Light v95, libiota " IOTA_VERSION_STRING);

  qc_iota_daemon_set_connected(g_qc_iota_daemon, g_is_qc_iota_dev_connected);

  return g_qc_iota_daemon;
}

/**
 * Updates the power switch state to on. This method should be
 * called from the daemon thread context.
 */
static void set_power_switch_on_(void* context) {
  set_power_switch_(GoogOnOff_ON_OFF_STATE_ON);
}

/**
 * Updates the power switch state to off. This method should be
 * called from the daemon thread context.
 */
static void set_power_switch_off_(void* context) {
  set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);
}

/**
 * CLI function to handle power switch on off toggle.
 */
static A_INT32 cli_update_power_switch_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc != 2) {
    IOTA_LOG_INFO("Expected on/off state");
    return A_ERROR;
  }

  if (!stricmp(argv[1], "on")) {
    qc_iota_daemon_queue_application_job(g_qc_iota_daemon, set_power_switch_on_,
                                         NULL);
  } else if (!stricmp(argv[1], "off")) {
    qc_iota_daemon_queue_application_job(g_qc_iota_daemon,
                                         set_power_switch_off_, NULL);
  } else {
    IOTA_LOG_INFO("Invalid power switch state");
  }

  return A_OK;
}

/**
 * Entry point to iota light application. This function is
 * called from app_start.
 */
void qc_iota_app_main(void) {
  QcIotaAppConfig config = (QcIotaAppConfig){
      .cli_commands = iota_light_cli_commands,
      .num_commands =
          sizeof(iota_light_cli_commands) / sizeof(iota_light_cli_commands[0]),
      .create_daemon = create_daemon_,
  };

  qc_iota_dev_framework_init(&config);
}
