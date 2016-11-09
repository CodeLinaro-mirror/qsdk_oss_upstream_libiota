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
#include "examples/common/devices/light.h"
#include "examples/host/framework/dev_framework.h"

#include "iota/alloc.h"
#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "platform/host/daemon.h"

IotaDaemon* g_iota_daemon;
IotaStatus (*app_onoff_set_state)(GoogOnOff_OnOffState on) = NULL;
IotaStatus (*app_dimmer_set_state)(float brightness) = NULL;
IotaStatus (*app_color_xy_set_state)(float color_x, float color_y) = NULL;
IotaStatus (*app_color_temp_set_state)(int32_t color_temp) = NULL;

GoogLightDevice* g_light;

extern volatile bool app_should_run;

IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  // Create the example light interface.
  g_light = GoogLightDevice_create(GoogLightDevice_WITH_ALL_COMPONENTS);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light, (IotaModelManifestId){"AIAAA"});
  if (iota_device == NULL) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogLightDevice_destroy(g_light);
    return NULL;
  }

  // Create the platform daemon.
  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  const char* instance_name = host_get_instance_name();

  g_iota_daemon = host_iota_daemon_create(
      iota_device, instance_name ? instance_name : "light",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys});

  // Set default state of traits on the light.
  example_light_configure(g_light, g_iota_daemon, "Host Light");

  return g_iota_daemon;
}

static host_cli_command host_cli_light_commands[] = {
    {.name = "iota-update-power-switch",
     .help = "Turn on/off power switch",
     .function = example_light_update_power_switch_cli},
};

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.");
  IOTA_LOG_MEMORY_STATS(IOTA_APP_START_LOG_STR);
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
  host_cli_register_cmds(host_cli_light_commands,
                         COUNT_OF(host_cli_light_commands));

  // Wait until handled signal arrives. The daemon is running on a separate
  // thread at this point and any additional application code can execute.
  while (app_should_run) {
    pause();
  }
  host_iota_daemon_stop_and_destroy(g_iota_daemon);
  return 0;
}
