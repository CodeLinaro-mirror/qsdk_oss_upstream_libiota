// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>

#include "iota/trait/gen/goog_brightness.h"
#include "iota/trait/gen/goog_on_off.h"
#include "iota/trait/gen/goog_device.h"
#include "platform/host/daemon.h"
#include "src/log.h"

// Brightess disabled until we sort out device definition updates
#define USE_BRIGHTNESS 0

IotaDaemon* iota_daemon;

// Signal handler to gracefully shut down the daemon.
void signal_handler(int sig) {
  fprintf(stderr, "Shutting down daemon\n");
  iota_daemon_shutdown(iota_daemon);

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
  if (!iota_status_is_success(status)) {
    IOTA_LOG_INFO("Registration Failed, Status=%d.\n", status);
    exit(-1);
  }
  IOTA_LOG_INFO("Registration Succeeded.\n");
}

static IotaStatus onoff_setconfig_(GoogOnOff* self,
                                   GoogOnOff_SetConfig_Params* params,
                                   GoogOnOff_SetConfig_Results* result,
                                   GoogOnOff_Errors* errors,
                                   void* user_data) {
  IOTA_LOG_INFO(" _\n");
  IOTA_LOG_INFO("(%c)\n",
                (params->state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =\n");
  GoogOnOff_set_state(self, (GoogOnOff_State){.state = params->state});
  return kIotaStatusSuccess;
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.\n");

  char* registration_ticket = NULL;

  int opt;
  while ((opt = getopt(argc, argv, "r:")) != -1) {
    switch (opt) {
      case 'r': {
        registration_ticket = strdup(optarg);
        break;
      }
    }
  }

  GoogDevice* device = GoogDevice_create("device", NULL);
  GoogDevice_set_state(device,
                       (GoogDevice_State){.name = "HAL",
                                          .description = "HAL 9000",
                                          .hardware_id = "HAL 9000 v1.0",
                                          .serial_number = "1",
                                          .firmware_version = "v0.9beta"});

  GoogOnOff* onoff = GoogOnOff_create("switch", NULL);

  GoogOnOff_set_callbacks(
      onoff, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  GoogOnOff_set_state(onoff,
                      (GoogOnOff_State){.state = GoogOnOff_ON_OFF_STATE_ON});

#if USE_BRIGHTNESS
  GoogBrightness* bright = GoogBrightness_create("dimmer");
#endif

  IotaTrait* traits[] = {
    (IotaTrait*)device,
    (IotaTrait*)onoff,
#if USE_BRIGHTNESS
    (IotaTrait*)bright,
#endif
  };

  iota_daemon =
      iota_daemon_create(traits, iota_traits_count(sizeof(traits)), "light");

  register_signal_handler();

  if (registration_ticket != NULL) {
    iota_daemon_register(iota_daemon, registration_ticket,
                         registration_complete_, NULL);
  }

  iota_daemon_run(iota_daemon);

  iota_daemon_destroy(iota_daemon);

  if (registration_ticket != NULL) {
    free(registration_ticket);
  }

  return 0;
}
