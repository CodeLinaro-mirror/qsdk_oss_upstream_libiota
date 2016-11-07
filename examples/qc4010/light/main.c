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

#include "examples/qc4010/framework/dev_framework.h"

#include "iota/alloc.h"
#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/version.h"

#include "examples/common/devices/light.h"
#include "platform/qc4010/daemon.h"

#include "base.h"
#include "qcom_cli.h"
#include "qcom_system.h"
#include "targaddrs.h"

#include "threadx/tx_api.h"

IotaDaemon* g_iota_daemon = NULL;
IotaStatus (*app_onoff_set_state)(GoogOnOff_OnOffState on) = NULL;
IotaStatus (*app_dimmer_set_state)(float brightness) = NULL;
IotaStatus (*app_color_xy_set_state)(float color_x, float color_y) = NULL;
IotaStatus (*app_color_temp_set_state)(int32_t color_temp) = NULL;

GoogLightDevice* g_light = NULL;

/**
 * CLI function to handle power switch on off toggle.
 */
static A_INT32 cli_update_power_switch_(A_INT32 argc, A_CHAR* argv[]) {
  if (example_light_update_power_switch_with_status(argc, argv) == 0) {
    return A_OK;
  } else {
    return A_ERROR;
  }
}

static console_cmd_t iota_light_cli_commands[] = {
    {.name = (A_CHAR*)"iota-update-power-switch",
     .description =
         (A_CHAR*)"iota-update-power_switch <\"on\"/\"off\">: change the "
                  "power switch state to on or off",
     .execute = cli_update_power_switch_},
};

IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  // If the SDK version is not at least 5.0.0.64, create a simple light device
  // as larger body lengths are not supported until this version.
  int optional_components = GoogLightDevice_WITH_DIMMER;
  if (qc_iota_sdk_version_compare("5.0.0.64") >= 0) {
    optional_components = GoogLightDevice_WITH_ALL_COMPONENTS;
  }

  g_light = GoogLightDevice_create(optional_components);

  // A light device must have a model manifest id prefix of AI.
  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light, (IotaModelManifestId){"AIAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogLightDevice_destroy(g_light);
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
  g_iota_daemon = qc_iota_daemon_create(iota_device, "light", &oauth2_keys);

  example_light_configure(g_light, g_iota_daemon, "QC4010 Light");
  return g_iota_daemon;
}

/**
 * Entry point to iota light application. This function is
 * called from app_start.
 */
void qc_iota_app_main(void) {
  IOTA_LOG_MEMORY_STATS(IOTA_APP_START_LOG_STR);
  QcIotaFrameworkConfig config = (QcIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = iota_light_cli_commands,
              .num_commands =
                  sizeof(iota_light_cli_commands) / sizeof(console_cmd_t),
              .builder = create_daemon_,
          },
      .user_data = NULL,
  };

  qc_iota_dev_framework_init(&config);
}
