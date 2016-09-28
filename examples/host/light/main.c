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

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "iota/oauth_keys.h"
#include "iota/trait/gen/goog_device.h"
#include "iota/trait/gen/goog_light_device.h"
#include "platform/host/daemon.h"
#include "iota/log.h"

static IotaDaemon* g_iota_daemon_;
static GoogLightDevice* g_light_;
static char* g_cacert_file_;

/**
 * Signals the handler to gracefully shut down the daemon.
 */
void signal_handler(int sig) {
  // Reset the handler to default for this signal so that future attempts
  // kill the program.
  struct sigaction action;
  action.sa_handler = SIG_DFL;
  if (sigemptyset(&action.sa_mask) != 0) {
    perror("sigemptyset failed: ");
    exit(1);
  }
  action.sa_flags = 0;
  if (sigaction(sig, &action, NULL) != 0) {
    perror("sigaction failed in handler: ");
    exit(1);
  }
}

void register_signal_handler() {
  struct sigaction action;
  action.sa_handler = signal_handler;
  if (sigemptyset(&action.sa_mask) != 0) {
    perror("sigemptyset failed: ");
    exit(1);
  }
  action.sa_flags = 0;

  if (sigaction(SIGINT, &action, NULL) != 0) {
    perror("Setting signal failed\n");
    exit(1);
  }
}

static IotaTraitCallbackStatus device_setconfig_(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* errors,
    void* user_data) {
  GoogDevice_State device_state;
  GoogDevice_get_state(self, &device_state);

  strncpy(device_state.name, params->name, sizeof(device_state.name));
  strncpy(device_state.location, params->location,
          sizeof(device_state.location));
  strncpy(device_state.description, params->description,
          sizeof(device_state.description));

  IotaStatus status =
      iota_daemon_write_device_state(g_iota_daemon_, &device_state);
  if (!is_iota_status_success(status)) {
    printf("Error saving device state: %d\n", status);
  }
  GoogDevice_set_state(self, &device_state);

  return kIotaTraitCallbackStatusSuccess;
}

static void onoff_set_state_(GoogOnOff* on_off,
                             GoogOnOff_OnOffState on_off_state) {
  IOTA_LOG_INFO("turning light %s",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));
  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");
  GoogOnOff_State state = {.state = on_off_state};
  GoogOnOff_set_state(on_off, &state);
}

static void dimmer_set_state_(GoogBrightness* brightness,
                              float brightness_state) {
  static const int kSteps = 10;
  char histogram[kSteps + 1];

  int max_step = brightness_state * (kSteps + 1);
  if (max_step > kSteps) {
    max_step = kSteps;
  }
  for (int i = 0; i < kSteps; ++i) {
    histogram[i] = (i < max_step ? '*' : ' ');
  }
  histogram[kSteps] = '\0';
  IOTA_LOG_INFO("Bright: |%s|", histogram);
  GoogBrightness_State state = {.brightness = brightness_state};
  GoogBrightness_set_state(brightness, &state);
}

static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  onoff_set_state_(self, params->state);
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus dimmer_setconfig_(
    GoogBrightness* self,
    GoogBrightness_SetConfig_Params* params,
    GoogBrightness_SetConfig_Results* result,
    GoogBrightness_Errors* errors,
    void* user_data) {
  dimmer_set_state_(self, params->brightness);

  GoogOnOff_State on_off_state;
  GoogOnOff* on_off = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_get_state(on_off, &on_off_state);
  if (params->brightness == 0 &&
      on_off_state.state == GoogOnOff_ON_OFF_STATE_ON) {
    IOTA_LOG_INFO("Brightness is zero, turning light off.");
    onoff_set_state_(on_off, GoogOnOff_ON_OFF_STATE_OFF);
  } else if (params->brightness != 0 &&
             on_off_state.state == GoogOnOff_ON_OFF_STATE_OFF) {
    IOTA_LOG_INFO("Brightness is non-zero, turning light on.");
    onoff_set_state_(on_off, GoogOnOff_ON_OFF_STATE_ON);
  }
  return kIotaTraitCallbackStatusSuccess;
}

static IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  g_light_ = GoogLightDevice_create(GoogLightDevice_WITH_DIMMER);

  GoogDevice* device_trait = GoogLightDevice_get_device(g_light_);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogOnOff* onoff = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_set_callbacks(
      onoff, NULL, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  GoogOnOff_State on_off_state = {.state = GoogOnOff_ON_OFF_STATE_OFF};
  GoogOnOff_set_state(onoff, &on_off_state);

  GoogBrightness* dimmer = GoogLightDevice_get_dimmer(g_light_);
  GoogBrightness_set_callbacks(
      dimmer, NULL,
      (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light_, (IotaModelManifestId){"AIAAA"});

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };
  g_iota_daemon_ = host_iota_daemon_create(
      iota_device, "light",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys,
                              .cacert_file = g_cacert_file_});

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  GoogDevice_State device_state = {};
  if (!is_iota_status_success(
          iota_daemon_read_device_state(g_iota_daemon_, &device_state))) {
    // Set defaults if the read failed.
    strcpy(device_state.name, "HAL");
    strcpy(device_state.description, "HAL 9000");
  }
  // Set fixed hardware values.
  strcpy(device_state.hardware_id, "HAL 9000 v1.0");
  strcpy(device_state.serial_number, "1");
  strcpy(device_state.firmware_version, "v0.92beta");
  GoogDevice_set_state(device_trait, &device_state);

  return g_iota_daemon_;
}

static void registration_complete_(IotaStatus status, void* context) {
  if (!is_iota_status_success(status)) {
    IOTA_LOG_INFO("Registration Failed, Status=%d.", status);
  } else {
    IOTA_LOG_INFO("Registration Succeeded.");
  }
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.");

  char* registration_ticket = NULL;
  g_cacert_file_ = NULL;

  int opt;
  while ((opt = getopt(argc, argv, "r:c:")) != -1) {
    switch (opt) {
      case 'r': {
        registration_ticket = strdup(optarg);
        break;
      }
      case 'c': {
        g_cacert_file_ = strdup(optarg);
        break;
      }
    }
  }

  // Register signal handler to catch interrupt.
  register_signal_handler();

  // Create the daemon and run it.
  host_iota_daemon_create_and_run((void*)create_daemon_);

  // TODO(prashanthsw): Investigate network manager libraries to change
  // connection state on network events.

  // Force the daemon to the connected state.
  host_iota_daemon_set_connected(g_iota_daemon_, true);

  // Register the device.
  if (registration_ticket != NULL) {
    host_iota_daemon_register(g_iota_daemon_, registration_ticket,
                              registration_complete_, NULL);
  }

  // Wait until a handled signal arrives.
  pause();

  host_iota_daemon_stop_and_destroy(g_iota_daemon_);

  if (registration_ticket != NULL) {
    free(registration_ticket);
  }
  if (g_cacert_file_ != NULL) {
    free(g_cacert_file_);
  }

  return 0;
}
