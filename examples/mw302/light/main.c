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
#include <led_indicator.h>
#include <cli.h>
#include <wm_os.h>
#include <wmstdio.h>

#include "examples/mw302/common/dev_framework.h"
#include "iota/log.h"
#include "iota/map.h"
#include "iota/version.h"
#include "iota/provider/log.h"
#include "iota/oauth_keys.h"
#include "iota/trait/gen/goog_device.h"
#include "iota/trait/gen/goog_light_device.h"
#include "platform/mw302/daemon.h"
#include "platform/mw302/mw_log.h"

static GoogLightDevice* g_light_ = NULL;

/** Sets the on off trait state and the led state. */
static void set_power_switch_(GoogOnOff_OnOffState state) {
  IOTA_LOG_INFO("turning light %s",
                (state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));

  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)", (state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");

  if (state == GoogOnOff_ON_OFF_STATE_ON) {
    led_on(board_led_2());
  } else {
    led_off(board_led_2());
  }

  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  IOTA_MAP_SET(GoogOnOff_get_state(power_switch), state, state);
}

/**
 * Handles the GoogDevice.SetConfig trait callback. The libiota framework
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
    return kIotaTraitCallbackStatusFailure;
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

IotaDaemon* create_daemon_() {
  g_light_ =
      GoogLightDevice_create(GoogLightDevice_WITHOUT_OPTIONAL_COMPONENTS);

  GoogDevice* device_trait = GoogLightDevice_get_device(g_light_);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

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

  g_iota_daemon = mw_iota_daemon_create(iota_device, "light", &oauth2_keys);

  // Set the GoogDevice callbacks.
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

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
               "Example Light v95, libiota " IOTA_VERSION_STRING);

  mw_iota_daemon_set_connected(g_iota_daemon, is_mw_iota_dev_connected);
  return g_iota_daemon;
}

/**
 * Update the power switch state to on. This method should be
 * called from the daemon thread context.
 */
static void set_power_switch_on_(void* context) {
  set_power_switch_(GoogOnOff_ON_OFF_STATE_ON);
}

/**
 * Update the power switch state to off. This method should be
 * called from the daemon thread context.
 */
static void set_power_switch_off_(void* context) {
  set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);
}

/**
 * CLI function to handle power switch on off toggle.
 */
static void cli_update_power_switch_(int argc, char** argv) {
  if (argc != 2) {
    IOTA_LOG_INFO("Expected on / off state");
    return;
  }

  if (!strcasecmp(argv[1], "on")) {
    mw_iota_daemon_queue_application_job(g_iota_daemon, set_power_switch_on_,
                                         NULL);
  } else if (!strcasecmp(argv[1], "off")) {
    mw_iota_daemon_queue_application_job(g_iota_daemon, set_power_switch_off_,
                                         NULL);
  } else {
    IOTA_LOG_INFO("Invalid power switch state");
  }

  return;
}

// Statically declared struct containing application specific CLI commands to
// ensure it is alive for cli interaction.
static struct cli_command app_cli_commands[] = {
    {.name = "iota-update-power-switch",
     .help = "<on/off>",
     .function = cli_update_power_switch_},
};

int main(void) {
  int rv = wmstdio_init(UART0_ID, 0);
  if (rv < 0) {
    IOTA_LOG_ERROR("wmstdio_init failed: %d", rv);
    return rv;
  }
  iota_set_log_function(&mw_iota_log);

  cli_init();
  mw_iota_dev_framework_init();

  cli_register_commands(app_cli_commands,
                        sizeof(app_cli_commands) / sizeof(app_cli_commands[0]));

  rv = wmtime_init();
  if (rv < 0) {
    IOTA_LOG_ERROR("wmtime_init failed: %d", rv);
    return rv;
  }

  IOTA_LOG_INFO("Iota Light: application started");

  mw_iota_daemon_create_and_run(create_daemon_);

  // A busy loop for the example.  The daemon is running on a separate thread at
  // this point and any additional application code can execute.
  while (1) {
    /* Sleep 10 seconds */
    os_thread_sleep(os_msec_to_ticks(10000));
  }
  return 0;
}
