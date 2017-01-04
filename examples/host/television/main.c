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

#include <unistd.h>

#include "examples/common/utils.h"
#include "examples/common/devices/television.h"
#include "examples/host/framework/dev_framework.h"

#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/version.h"
#include "platform/host/daemon.h"

IotaDaemon* g_iota_daemon = NULL;
GoogTelevisionDevice* g_television = NULL;

extern volatile bool app_should_run;

static IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  // Create a new goog.TelevisionDevice interface.
  g_television = GoogTelevisionDevice_create(
      GoogTelevisionDevice_WITH_ALL_COMPONENTS);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_television, (IotaModelManifestId){"ARAAA"});
  if (iota_device == NULL) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogTelevisionDevice_destroy(g_television);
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
      iota_device, instance_name ? instance_name : "television",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys});

  // Set default state of traits on the television.
  example_television_configure(g_television, g_iota_daemon, "Host Television");

  return g_iota_daemon;
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting television example.");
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
  while (app_should_run) {
    pause();
  }
  host_iota_daemon_stop_and_destroy(g_iota_daemon);
  return 0;
}
