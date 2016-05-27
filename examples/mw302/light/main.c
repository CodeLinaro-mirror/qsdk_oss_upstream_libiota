// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <app_framework.h>
#include <cli.h>
#include <led_indicator.h>
#include <psm.h>
#include <wm_os.h>
#include <wmstdio.h>

#include "iota/provider/log.h"
#include "iota/trait/gen/goog_device.h"
#include "iota/trait/gen/goog_on_off.h"
#include "platform/mw302/daemon.h"
#include "platform/mw302/mw_log.h"

static const char kLightLogger[] = "iota_light";

static bool global_connected = false;
static IotaDaemon* iota_daemon = NULL;

static os_semaphore_t wlan_sem;

int common_event_handler(int event, void* data) {
  switch (event) {
    case AF_EVT_WLAN_INIT_DONE: {
      int provisioned = (int)data;
      wmlog(kLightLogger, "provisioned = %d", provisioned);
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
    case AF_EVT_NORMAL_CONNECTED: {
      global_connected = true;
      if (iota_daemon != NULL) {
        mw_iota_daemon_set_connected(iota_daemon, true);
      }
      // Effect of app_sta_start.
      os_semaphore_put(&wlan_sem);
      break;
    }
    case AF_EVT_NORMAL_CONNECTING:
    // Fall through intended.
    case AF_EVT_NORMAL_LINK_LOST: {
      global_connected = false;
      if (iota_daemon != NULL) {
        mw_iota_daemon_set_connected(iota_daemon, false);
      }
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
  wmlog(kLightLogger, " _");
  wmlog(kLightLogger, "(%c)",
        (params->state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  wmlog(kLightLogger, " =");

  if (params->state == GoogOnOff_ON_OFF_STATE_ON) {
    led_on(board_led_2());
  } else {
    led_off(board_led_2());
  }

  GoogOnOff_set_state(self, (GoogOnOff_State){.state = params->state});
  return kIotaTraitCallbackStatusSuccess;
}

IotaDaemon* build_daemon_() {
  GoogOnOff* onoff = GoogOnOff_create("powerSwitch", NULL);

  GoogOnOff_set_callbacks(
      onoff, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  GoogOnOff_set_state(onoff,
                      (GoogOnOff_State){.state = GoogOnOff_ON_OFF_STATE_ON});

  IotaTrait* traits[] = {
      (IotaTrait*)onoff,
  };

  // TODO(jmccullough): Read keys from somewhere.
  // Keys owners:
  //   avakulenko@google.com
  //   gene@chromium.org
  //   vitalybuka@chromium.org
  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = "AIzaSyACK3oZtmIylUKXiTMqkZqfuRiCgQmQSAQ",
      .oauth2_client_id =
          "338428340000-vkb4p6h40c7kja1k3l70kke8t615cjit.apps."
          "googleusercontent.com",
      .oauth2_client_secret = "LS_iPYo_WIOE0m2VnLdduhnx",
  };

  iota_daemon = mw_iota_daemon_create(traits, iota_traits_count(sizeof(traits)),
                                      "light", &oauth2_keys);

  GoogDevice* goog_device = iota_daemon_get_goog_device(iota_daemon);
  GoogDevice_set_state(goog_device,
                       (GoogDevice_State){.name = "SAL",
                                          .description = "SAL 9000",
                                          .hardware_id = "SAL 9000 v1.0",
                                          .serial_number = "2",
                                          .firmware_version = "v0.91beta"});

  mw_iota_daemon_set_connected(iota_daemon, global_connected);
  return iota_daemon;
}

void register_(int argc, char** argv) {
  if (iota_daemon == NULL) {
    wmlog_e(kLightLogger, "Daemon not initialized");
    return;
  }

  if (argc != 2) {
    wmlog_e(kLightLogger, "Expected registration token");
    return;
  }

  wmlog(kLightLogger, "Registering with ticket %s", argv[1]);
  IotaStatus status = mw_iota_daemon_register(iota_daemon, argv[1]);
  wmlog(kLightLogger, "Registration success=%d status_code=%d",
        iota_status_is_success(status), status);
}

void wifi_connect_(int argc, char** argv) {
  if (argc < 2) {
    wmlog_e(kLightLogger, "Expected ssid");
    return;
  }

  // Try to connect to stored AP.

  struct wlan_network wlan_config = (struct wlan_network){
      .name = "target", .ip = {.ipv4.addr_type = ADDR_TYPE_DHCP},
  };

  strcpy(wlan_config.ssid, argv[1]);

  if (argc > 2) {
    wmlog(kLightLogger, "Trying to connect w/WPA2");
    // global_network_config.security.type = WLAN_SECURITY_WILDCARD;
    wlan_config.security.type = WLAN_SECURITY_WPA2;
    strcpy(wlan_config.security.psk, argv[2]);
    wlan_config.security.psk_len = strlen(argv[2]);
  }

  // TODO(jmccullough): security.
  wmlog(kLightLogger, "connecting to : %s", argv[1]);
  app_sta_save_network_and_start(&wlan_config);
}

int main(void) {
  int rv = wmstdio_init(UART0_ID, 0);
  if (rv < 0) {
    wmlog_e(kLightLogger, "wmstdio_init failed: %d", rv);
    return rv;
  }

  cli_init();
  framework_init();

  wmlog(kLightLogger, "Iota Light: application started");

  rv = wmtime_init();
  if (rv < 0) {
    wmlog_e(kLightLogger, "wmtime_init failed: %d", rv);
    return rv;
  }

  struct cli_command commands[] = {
      {.name = "iota-register", .help = "<ticket_id>", .function = register_},
      {.name = "iota-connect",
       .help = "<SSID> [pass phrase]",
       .function = wifi_connect_},
  };

  cli_register_commands(commands, sizeof(commands) / sizeof(commands[0]));

  iota_set_log_function(&mw_iota_log);
  mw_iota_daemon_create_and_run(build_daemon_);

  while (1) {
    /* Sleep 10 seconds */
    os_thread_sleep(os_msec_to_ticks(10000));
  }
  return 0;
}
