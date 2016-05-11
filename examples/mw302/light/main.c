// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <app_framework.h>
#include <cli.h>
#include <psm.h>
#include <wm_os.h>
#include <wmstdio.h>

#include "iota/trait/gen/goog_device.h"
#include "iota/trait/gen/goog_on_off.h"
#include "platform/mw302/daemon.h"
#include "src/log.h"

static const char kLightLogger[] = "iota_light";

static IotaDaemon* iota_daemon = NULL;

static os_semaphore_t wlan_sem;

int common_event_handler(int event, void* data) {
  switch (event) {
    case AF_EVT_WLAN_INIT_DONE: {
      int provisioned = (int)data;
      if (provisioned) {
        app_sta_start();
      } else {
        os_semaphore_put(&wlan_sem);
      }
      // Initialize cli.
      psm_cli_init();
      wlan_cli_init();
      break;
    }
    case AF_EVT_NORMAL_CONNECTING: {
      // Effect of app_sta_start.
      os_semaphore_put(&wlan_sem);
      break;
    }
  }
  return 0;
}

/** Initializes the app_framework. */
int framework_init() {
  int rv;
  rv = os_semaphore_create(&wlan_sem, "ws");
  if (rv < 0) {
    return rv;
  }
  // Consume initial put.
  os_semaphore_get(&wlan_sem, OS_WAIT_FOREVER);

  rv = app_framework_start(common_event_handler);
  if (rv < 0) {
    return rv;
  }

  /** Blocks for wifi initialization. */
  rv = os_semaphore_get(&wlan_sem, os_msec_to_ticks(5000));
  return rv;
}

static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  IOTA_LOG_INFO(" _\n");
  IOTA_LOG_INFO("(%c)\n",
                (params->state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =\n");
  GoogOnOff_set_state(self, (GoogOnOff_State){.state = params->state});
  return kIotaTraitCallbackStatusSuccess;
}

IotaDaemon* build_daemon_() {
  GoogDevice* device = GoogDevice_create("device", NULL);
  GoogDevice_set_state(device,
                       (GoogDevice_State){.name = "SAL",
                                          .description = "SAL 9000",
                                          .hardware_id = "SAL 9000 v1.0",
                                          .serial_number = "2",
                                          .firmware_version = "v0.91beta"});

  GoogOnOff* onoff = GoogOnOff_create("switch", NULL);

  GoogOnOff_set_callbacks(
      onoff, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  GoogOnOff_set_state(onoff,
                      (GoogOnOff_State){.state = GoogOnOff_ON_OFF_STATE_ON});

  IotaTrait* traits[] = {
      (IotaTrait*)device, (IotaTrait*)onoff,
  };

  return iota_daemon_create(traits, iota_traits_count(sizeof(traits)), "light");
}

int main(void) {
  wmstdio_init(UART0_ID, 0);

  cli_init();
  framework_init();

  wmprintf("Iota Light: application started\r\n");

  int rv = wmtime_init();
  if (rv < 0) {
    wmlog_e(kLightLogger, "wmtime_init failed: %d\r\n", rv);
    return rv;
  }

  iota_daemon = build_daemon_();
  iota_daemon_run_in_background(iota_daemon);

  int count = 0;
  while (1) {
    count++;
    wmprintf("Iota Light: iteration %d\r\n", count);

    /* Sleep  5 seconds */
    os_thread_sleep(os_msec_to_ticks(5000));
  }
  return 0;
}
