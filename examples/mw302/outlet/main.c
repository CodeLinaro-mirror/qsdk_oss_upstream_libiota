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
#include <led_indicator.h>
#include <wm_os.h>
#include <wmstdio.h>

#include "examples/mw302/common/dev_framework.h"
#include "iota/log.h"
#include "iota/map.h"
#include "iota/provider/log.h"
#include "iota/oauth_keys.h"
#include "iota/schema/traits/goog_device.h"
#include "iota/schema/interfaces/goog_outlet_device.h"
#include "iota/version.h"
#include "platform/mw302/daemon.h"
#include "platform/mw302/mw_log.h"

static GoogOutletDevice* g_outlet_ = NULL;
GoogOnOff_OnOffState g_on_off_state_;

/** Sets the on off trait state and the led state. */
static void set_power_switch_(GoogOnOff_OnOffState state) {
  IOTA_LOG_INFO("turning outlet %s",
                (state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));

  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)", (state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");

  if (state == GoogOnOff_ON_OFF_STATE_ON) {
    led_on(board_led_2());
  } else {
    led_off(board_led_2());
  }

  GoogOnOff* power_switch = GoogOutletDevice_get_power_switch(g_outlet_);
  IOTA_MAP_SET(GoogOnOff_get_state(power_switch), state, state);
  g_on_off_state_ = state;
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

  IotaStatus status =
      iota_daemon_write_device_state(g_iota_daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Error saving device state: %d\n", status);
  }
  return kIotaTraitCallbackStatusSuccess;
}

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

void show_histogram_(float brightness) {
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

void dimmer_set_state_(GoogBrightness* self, float brightness_state) {
  // Optionally, render the brightness as a simple graph
  show_histogram_(brightness_state);

  IOTA_MAP_SET(GoogBrightness_get_state(self), brightness, brightness_state);

  if (brightness_state == 0 && g_on_off_state_ == GoogOnOff_ON_OFF_STATE_ON) {
    IOTA_LOG_INFO("Brightness is zero, turning outlet off.");
    set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);
  } else if (brightness_state != 0 &&
             g_on_off_state_ == GoogOnOff_ON_OFF_STATE_OFF) {
    IOTA_LOG_INFO("Brightness is non-zero, turning outlet on.");
    set_power_switch_(GoogOnOff_ON_OFF_STATE_ON);
  }
}

static IotaTraitCallbackStatus dimmer_setconfig_(
    GoogBrightness* self,
    GoogBrightness_SetConfig_Params* params,
    GoogBrightness_SetConfig_Results* result,
    GoogBrightness_Errors* errors,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, brightness)) {
    IOTA_LOG_WARN("OnOff SetConfig missing state");
    return kIotaTraitCallbackStatusSuccess;
  }
  dimmer_set_state_(self, IOTA_MAP_GET(params, brightness));
  return kIotaTraitCallbackStatusSuccess;
}

IotaDaemon* create_daemon_() {
  g_outlet_ = GoogOutletDevice_create(GoogOutletDevice_WITH_ALL_COMPONENTS);

  GoogDevice* device_trait = GoogOutletDevice_get_device(g_outlet_);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogOnOff* on_off = GoogOutletDevice_get_power_switch(g_outlet_);
  GoogOnOff_set_callbacks(
      on_off, NULL, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);

  GoogBrightness* dimmer = GoogOutletDevice_get_dimmer(g_outlet_);
  GoogBrightness_set_callbacks(
      dimmer, NULL,
      (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});

  // Initialize the dimmer to be at half brightness
  dimmer_set_state_(dimmer, 0.5);

  // A outlet device must have a model manifest id prefix of AG.
  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_outlet_, (IotaModelManifestId){"AGAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogOutletDevice_destroy(g_outlet_);
    return NULL;
  }

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  g_iota_daemon = mw_iota_daemon_create(iota_device, "outlet", &oauth2_keys);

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
               "Example Outlet v95, libiota " IOTA_VERSION_STRING);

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

  IOTA_LOG_INFO("Iota Outlet: application started");

  mw_iota_daemon_create_and_run(create_daemon_);
  mw_iota_daemon_set_connected(g_iota_daemon, is_mw_iota_dev_connected);

  // A busy loop for the example.  The daemon is running on a separate thread at
  // this point and any additional application code can execute.
  while (1) {
    /* Sleep 10 seconds */
    os_thread_sleep(os_msec_to_ticks(10000));
  }
  return 0;
}
