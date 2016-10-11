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

#include "examples/common/devices/light.h"
#include "examples/common/utils.h"
#include "examples/mw302/framework/dev_framework.h"

#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "platform/mw302/daemon.h"

IotaDaemon* g_iota_daemon = NULL;
IotaStatus (*app_onoff_set_state)(GoogOnOff_OnOffState onoff) = NULL;
IotaStatus (*app_dimmer_set_state)(float brightness) = NULL;
IotaStatus (*app_color_xy_set_state)(float color_x, float color_y) = NULL;
IotaStatus (*app_color_temp_set_state)(int32_t color_temp) = NULL;

static GoogLightDevice* g_light_ = NULL;

static IotaStatus set_power_switch_(GoogOnOff_OnOffState onoff) {
  (onoff == GoogOnOff_ON_OFF_STATE_ON) ? led_on(board_led_2())
                                       : led_off(board_led_2());
  return kIotaStatusSuccess;
}

static IotaStatus set_dimmer_(float brightness) {
  static const int kPeriodMillis = 30;

  int on_duty_cycle = kPeriodMillis * brightness;
  int off_duty_cycle = kPeriodMillis - on_duty_cycle;

  if (on_duty_cycle < 1) {
    led_off(board_led_2());
  } else if (off_duty_cycle < 1) {
    led_on(board_led_2());
  } else {
    led_blink(board_led_2(), on_duty_cycle, off_duty_cycle);
  }
  return kIotaStatusSuccess;
}

static void set_power_switch_callback_(void* context) {
  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  example_light_onoff_set_state(power_switch, (GoogOnOff_OnOffState)context);
}

static void cli_update_power_switch_(int argc, char** argv) {
  if (argc != 2) {
    IOTA_LOG_INFO("Expected on / off state");
  } else if (strcasecmp(argv[1], "on") == 0 ||
             strcasecmp(argv[1], "off") == 0) {
    GoogOnOff_OnOffState onoff_state =
        ((strcasecmp(argv[1], "on") == 0) ? GoogOnOff_ON_OFF_STATE_ON
                                          : GoogOnOff_ON_OFF_STATE_OFF);
    mw_iota_daemon_queue_application_job(
        g_iota_daemon, set_power_switch_callback_, (void*)onoff_state);
  } else {
    IOTA_LOG_INFO("Invalid power switch state");
  }
  return;
}

static struct cli_command app_cli_commands_[] = {
    {
        .name = "iota-update-power-switch",
        .help = "<on/off>",
        .function = cli_update_power_switch_,
    },
};

IotaDaemon* create_daemon_(void) {
  g_light_ = GoogLightDevice_create(GoogLightDevice_WITH_DIMMER |
                                    GoogLightDevice_WITH_COLOR_XY);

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

  example_light_configure(g_light_, g_iota_daemon, "MW302 Light");
  return g_iota_daemon;
}

int main(void) {
  MwIotaFrameworkConfig config = (MwIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = app_cli_commands_,
              .num_commands =
                  sizeof(app_cli_commands_) / sizeof(struct cli_command),
              .builder = create_daemon_,
          },
      .user_data = NULL,
  };

  app_onoff_set_state = &set_power_switch_;
  app_dimmer_set_state = &set_dimmer_;

  mw_iota_dev_framework_init(&config);

  // A busy loop for the example.  The daemon is running on a separate thread at
  // this point and any additional application code can execute.
  while (1) {
    /* Sleep 10 seconds */
    os_thread_sleep(os_msec_to_ticks(10000));
  }
  return 0;
}
