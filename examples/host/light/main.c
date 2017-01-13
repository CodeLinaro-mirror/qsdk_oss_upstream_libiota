/*
 * Copyright 2016-2017 Google Inc.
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
#include "examples/common/devices/light.h"
#include "examples/host/framework/dev_framework.h"

#include "iota/log.h"

IotaDaemon* g_iota_daemon = NULL;
GoogLightDevice* g_light = NULL;

static host_cli_command host_cli_light_commands[] = {
    {.name = "iota-update-power-switch",
     .help = "Turn on/off power switch",
     .function = example_light_update_power_switch_cli},
};

static IotaDaemon* create_light_daemon_(void) {
  IOTA_LOG_INFO("Inside create_light_daemon_");

  // Create the example light interface.
  g_light = GoogLightDevice_create(GoogLightDevice_WITH_ALL_COMPONENTS);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light, (IotaModelManifestId){"AIAAA"});
  if (iota_device == NULL) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogLightDevice_destroy(g_light);
    return NULL;
  }

  g_iota_daemon = host_framework_create_daemon("light", iota_device);

  // Set default state of traits on the light.
  example_light_configure(g_light, g_iota_daemon, "Host Light");

  return g_iota_daemon;
}

int main(int argc, char** argv) {
  HostIotaFrameworkConfig config = (HostIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = host_cli_light_commands,
              .num_commands = COUNT_OF(host_cli_light_commands),
              .builder = create_light_daemon_,
          },
      .argc = argc,
      .argv = argv,
      .user_data = NULL,
      .name = "light",
  };
  return host_framework_main(&config);
}
