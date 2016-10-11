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

#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "platform/host/daemon.h"

IotaDaemon* g_iota_daemon;
IotaStatus (*app_onoff_set_state)(GoogOnOff_OnOffState on) = NULL;
IotaStatus (*app_dimmer_set_state)(float brightness) = NULL;
IotaStatus (*app_color_xy_set_state)(float color_x, float color_y) = NULL;
IotaStatus (*app_color_temp_set_state)(int32_t color_temp) = NULL;

static GoogLightDevice* g_light_;

IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  // Create the example light interface.
  g_light_ = GoogLightDevice_create(GoogLightDevice_WITH_DIMMER |
                                    GoogLightDevice_WITH_COLOR_XY);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light_, (IotaModelManifestId){"AIAAA"});
  if (iota_device == NULL) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogLightDevice_destroy(g_light_);
    return NULL;
  }

  // Create the platform daemon.
  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  g_iota_daemon = host_iota_daemon_create(
      iota_device, "light",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys});

  // Set default state of traits on the light.
  example_light_configure(g_light_, g_iota_daemon, "Host Light");

  return g_iota_daemon;
}

#define HOST_CLI_MAX_COMMAND_NAME 256
#define HOST_CLI_MAX_ARGS 16

#define GOOG_COUNT_OF(arr_) (sizeof(arr_) / sizeof(arr_[0]))

typedef struct host_cli_command_ {
  char name[HOST_CLI_MAX_COMMAND_NAME];
  const char* help;
  void (*function)(int argc, const char** argv);
} host_cli_command;

static void host_cli_help_(int argc, const char** argv);
static void host_cli_update_power_switch_(int argc, const char** argv);

static host_cli_command host_cli_commands[] = {
    {.name = "help", .help = "Display help menu", .function = host_cli_help_},
    {.name = "?", .help = "Display help menu", .function = host_cli_help_},
    {.name = "iota-update-power-switch",
     .help = "Turn on/off power switch",
     .function = host_cli_update_power_switch_},
};

static void host_cli_help_(int argc, const char** argv) {
  int i;
  int cmd_count = GOOG_COUNT_OF(host_cli_commands);
  fprintf(stdout, "Help menu:\n");
  for (i = 0; i < cmd_count; i++) {
    host_cli_command cmd = host_cli_commands[i];
    fprintf(stdout, "%30s\t%s\n", cmd.name, cmd.help);
  }
}

static void host_set_power_switch_on_(void* context) {
  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  example_light_onoff_set_state(power_switch, GoogOnOff_ON_OFF_STATE_ON);
}

static void host_set_power_switch_off_(void* context) {
  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  example_light_onoff_set_state(power_switch, GoogOnOff_ON_OFF_STATE_OFF);
}

static void host_cli_update_power_switch_(int argc, const char** argv) {
  if (argc != 2) {
    IOTA_LOG_INFO("Expected on / off state");
    return;
  }

  if (!strcasecmp(argv[1], "on")) {
    host_iota_daemon_queue_application_job(g_iota_daemon,
                                           host_set_power_switch_on_, NULL);
  } else if (!strcasecmp(argv[1], "off")) {
    host_iota_daemon_queue_application_job(g_iota_daemon,
                                           host_set_power_switch_off_, NULL);
  } else {
    IOTA_LOG_INFO("Invalid power switch state");
  }

  return;
}

static host_cli_command* host_lookup_cli_command_(const char* name) {
  int i;
  int cmd_count = GOOG_COUNT_OF(host_cli_commands);

  for (i = 0; i < cmd_count; i++) {
    host_cli_command* cmd = &(host_cli_commands[i]);
    if (strcmp(name, cmd->name) == 0) {
      return cmd;
    }
  }
  return NULL;
}

static void host_process_cli_command_(char* str) {
  int argc = 0;
  const char* argv[HOST_CLI_MAX_ARGS];
  host_cli_command* cmd = NULL;

  char* ptr = strtok(str, " \t\n");
  while (ptr) {
    argv[argc] = ptr;
    argc++;
    ptr = strtok(NULL, " \t\n");
  }

  if (argc) {
    cmd = host_lookup_cli_command_(argv[0]);
    if (cmd) {
      cmd->function(argc, argv);
    } else {
      IOTA_LOG_WARN("Invalid cli command: %s", argv[0]);
    }
  }
}

static void handle_cli_fn_(void* args) {
  char* str = NULL;
  size_t n = 0;
  ssize_t read;
  fprintf(stdout, "\n");

  while (1) {
    fprintf(stdout, "> ");
    read = getline(&str, &n, stdin);
    if (read > 1) {
      host_process_cli_command_(str);
    } else if (read == -1) {
      IOTA_LOG_ERROR("Error reading cli, err: %s", strerror(errno));
      exit(1);
    }
  }

  if (str) {
    free(str);
  }
}

static void host_cli_init_() {
  pthread_t cli_thread;

  if (pthread_create(&cli_thread, NULL, (void*)&handle_cli_fn_, NULL)) {
    IOTA_LOG_ERROR("Failed to create CLI thread, err: %s", strerror(errno));
    exit(1);
  }
  pthread_detach(cli_thread);

  return;
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.");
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
  host_cli_init_();

  // Wait until handled signal arrives. The daemon is running on a separate
  // thread at this point and any additional application code can execute.
  pause();
  host_iota_daemon_stop_and_destroy(g_iota_daemon);
  return 0;
}
