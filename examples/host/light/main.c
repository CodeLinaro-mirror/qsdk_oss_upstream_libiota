// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string.h>
#include <unistd.h>

#include "iota/trait/brightness.h"
#include "iota/trait/onoff.h"
#include "iota/trait/device.h"
#include "platform/host/daemon.h"
#include "src/log.h"

// Brightess disabled until the state can be encoded.
#define USE_BRIGHTNESS 0

static void registration_complete_(IotaWeaveCloud* cloud,
                                   IotaStatus status,
                                   void* data) {
  if (!iota_status_is_success(status)) {
    IOTA_LOG_INFO("Registration Failed, Status=%d.\n", status);
    exit(-1);
  }
  IOTA_LOG_INFO("Registration Succeeded.\n");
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

  IotaDeviceTrait* device = iota_device_trait_create("device");
  IotaOnOffTrait* onoff = iota_onoff_trait_create("switch");
#if USE_BRIGHTNESS
  IotaBrightnessTrait* bright = iota_brightness_trait_create("dimmer");
#endif

  IotaTrait* traits[] = {
    (IotaTrait*)device,
    (IotaTrait*)onoff,
#if USE_BRIGHTNESS
    (IotaTrait*)bright,
#endif
  };

  IotaDaemon* daemon =
      iota_daemon_create(traits, iota_traits_count(sizeof(traits)), "light");

  if (registration_ticket != NULL) {
    iota_daemon_register(daemon, registration_ticket, registration_complete_,
                         NULL);
  }

  iota_daemon_run(daemon);

  iota_daemon_destroy(daemon);

  if (registration_ticket != NULL) {
    free(registration_ticket);
  }

  return 0;
}
