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
#include "examples/common/devices/wall_switch.h"
#include "examples/host/framework/dev_framework.h"

#include "iota/log.h"

IotaDaemon* g_iota_daemon = NULL;
GoogWallSwitchDevice* g_wall_switch = NULL;

static IotaDaemon* create_wall_switch_daemon_(void) {
  IOTA_LOG_INFO("Inside create_wall_switch_daemon_");

  // Create the example wall switch interface.
  g_wall_switch =
      GoogWallSwitchDevice_create(GoogWallSwitchDevice_WITH_ALL_COMPONENTS);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_wall_switch, (IotaModelManifestId){"AQAAA"});
  if (iota_device == NULL) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogWallSwitchDevice_destroy(g_wall_switch);
    return NULL;
  }

  g_iota_daemon = host_framework_create_daemon("wall_switch", iota_device);

  // Set default state of traits on the wall switch.
  example_wall_switch_configure(g_wall_switch, g_iota_daemon, "Wall Switch");

  return g_iota_daemon;
}

int main(int argc, char** argv) {
  HostIotaFrameworkConfig config = (HostIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = NULL,
              .num_commands = 0,
              .builder = create_wall_switch_daemon_,
          },
      .argc = argc,
      .argv = argv,
      .user_data = NULL,
      .name = "wall switch",
  };
  return host_framework_main(&config);
}
