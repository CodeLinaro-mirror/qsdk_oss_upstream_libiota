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

#include "examples/common/devices/hvac.h"
#include "examples/common/utils.h"
#include "examples/mw302/framework/dev_framework.h"

#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "platform/mw302/daemon.h"

IotaDaemon* g_iota_daemon = NULL;

/**
 * These methods should be implemented by the application to
 * change the physical state of the device. These methods are
 * called by the hvac device implemented in
 * examples/common/devices/hvac.c
 *
 * Returning a failure status will abort the state update and
 * send a failure to the weave server.
 */

IotaStatus (*app_subsystem_set_controller_mode)(
    GoogHvacSubsystemController_ControllerMode controller_mode) = NULL;
IotaStatus (*app_subsystem_set_display_units)(
    GoogTempUnitsSetting_TemperatureUnits units) = NULL;
IotaStatus(*app_subsystem_set_temperature_setting)(float degrees_celsius) = NULL;

GoogHvacControllerDevice* g_hvac = NULL;

IotaDaemon* create_daemon_(void) {
  g_hvac = GoogHvacControllerDevice_create(
      GoogHvacControllerDevice_WITH_ALL_COMPONENTS);

  // A hvac device must have a model manifest id prefix of AH.
  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_hvac, (IotaModelManifestId){"AHAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogHvacControllerDevice_destroy(g_hvac);
    return NULL;
  }

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  g_iota_daemon = mw_iota_daemon_create(iota_device, "hvac", &oauth2_keys);

  example_hvac_configure(g_hvac, g_iota_daemon, "MW302 Hvac");
  return g_iota_daemon;
}

int main(void) {
  MwIotaFrameworkConfig config = (MwIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = NULL,
              .num_commands = 0,
              .builder = create_daemon_,
          },
      .user_data = NULL,
  };

  mw_iota_dev_framework_init(&config);

  // A busy loop for the example.  The daemon is running on a separate thread at
  // this point and any additional application code can execute.
  while (1) {
    /* Sleep 10 seconds */
    os_thread_sleep(os_msec_to_ticks(10000));
  }
  return 0;
}
