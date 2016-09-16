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

#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>

#include "iota/trait/gen/goog_light_device.h"
#include "iota/trait/gen/goog_device.h"
#include "platform/host/daemon.h"
#include "src/log.h"

IotaDaemon* iota_daemon;

/**
 * Signals the handler to gracefully shut down the daemon.
 */
void signal_handler(int sig) {
  fprintf(stderr, "Shutting down daemon\n");
  host_iota_daemon_shutdown(iota_daemon);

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

static void registration_complete_(IotaWeaveCloud* cloud,
                                   IotaStatus status,
                                   void* data) {
  if (!is_iota_status_success(status)) {
    IOTA_LOG_INFO("Registration Failed, Status=%d.", status);
    exit(-1);
  }
  IOTA_LOG_INFO("Registration Succeeded.");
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
      iota_daemon_write_device_state(iota_daemon, &device_state);
  if (!is_iota_status_success(status)) {
    printf("Error saving device state: %d\n", status);
  }
  GoogDevice_set_state(self, &device_state);

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)",
                (params->state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");
  GoogOnOff_State on_off_state = {.state = params->state};
  GoogOnOff_set_state(self, &on_off_state);
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus dimmer_setconfig_(
    GoogBrightness* self,
    GoogBrightness_SetConfig_Params* params,
    GoogBrightness_SetConfig_Results* result,
    GoogBrightness_Errors* errors,
    void* user_data) {
  static const int kSteps = 10;
  char histogram[kSteps + 1];

  int max_step = params->brightness * (kSteps + 1);
  if (max_step > kSteps) {
    max_step = kSteps;
  }
  for (int i = 0; i < kSteps; ++i) {
    histogram[i] = (i < max_step ? '*' : ' ');
  }
  histogram[kSteps] = '\0';

  IOTA_LOG_INFO("Bright: |%s|", histogram);
  GoogBrightness_State brightness_state = {.brightness = params->brightness};
  GoogBrightness_set_state(self, &brightness_state);
  return kIotaTraitCallbackStatusSuccess;
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.");

  char* registration_ticket = NULL;
  char* cacert_file = NULL;

  int opt;
  while ((opt = getopt(argc, argv, "r:c:")) != -1) {
    switch (opt) {
      case 'r': {
        registration_ticket = strdup(optarg);
        break;
      }
      case 'c': {
        cacert_file = strdup(optarg);
        break;
      }
    }
  }

  GoogLightDevice* light =
      GoogLightDevice_create(GOOG_LIGHT_DEVICE_WITH_DIMMER, NULL);

  GoogDevice* device_trait = GoogLightDevice_get_device(light);
  GoogDevice_set_callbacks(
      device_trait, (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogOnOff* onoff = GoogLightDevice_get_power_switch(light);
  GoogOnOff_set_callbacks(
      onoff, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  GoogOnOff_State on_off_state = {.state = GoogOnOff_ON_OFF_STATE_ON};
  GoogOnOff_set_state(onoff, &on_off_state);

  GoogBrightness* dimmer = GoogLightDevice_get_dimmer(light);
  GoogBrightness_set_callbacks(
      dimmer, (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)light, (IotaModelManifestId){"AIAAA"});

  // TODO(jmccullough): Read keys from somewhere.
  // Keys owners:
  //   avakulenko@google.com
  //   gene@chromium.org
  //   vitalybuka@chromium.org
  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = "AIzaSyACK3oZtmIylUKXiTMqkZqfuRiCgQmQSAQ",
      .oauth2_client_id =
          "338428340000-vkb4p6h40c7kja1k3l70kke8t615cjit.apps."
          "googleusercontent.com",
      .oauth2_client_secret = "LS_iPYo_WIOE0m2VnLdduhnx"};
  iota_daemon = host_iota_daemon_create(
      iota_device, "light",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys,
                              .cacert_file = cacert_file});

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  GoogDevice_State device_state = {};
  if (!is_iota_status_success(
          iota_daemon_read_device_state(iota_daemon, &device_state))) {
    // Set defaults if the read failed.
    strcpy(device_state.name, "HAL");
    strcpy(device_state.description, "HAL 9000");
  }
  // Set fixed hardware values.
  strcpy(device_state.hardware_id, "HAL 9000 v1.0");
  strcpy(device_state.serial_number, "1");
  strcpy(device_state.firmware_version, "v0.92beta");
  GoogDevice_set_state(device_trait, &device_state);

  register_signal_handler();

  if (registration_ticket != NULL) {
    host_iota_daemon_register(iota_daemon, registration_ticket,
                              registration_complete_, NULL);
  }

  host_iota_daemon_run(iota_daemon);

  host_iota_daemon_destroy(iota_daemon);

  if (registration_ticket != NULL) {
    free(registration_ticket);
  }
  if (cacert_file != NULL) {
    free(cacert_file);
  }

  return 0;
}
