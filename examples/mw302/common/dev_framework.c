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

#include "examples/mw302/common/dev_framework.h"

#include <app_framework.h>
#include <psm.h>
#include <cli.h>
#include <wmsysinfo.h>

#include "platform/mw302/daemon.h"
#include "platform/mw302/mw_compat.h"

static const char kDevLogger[] = "iota_dev";

bool is_mw_iota_dev_connected = false;

/** An internal pointer to communicate with the daemon across callbacks. */
IotaDaemon* g_iota_daemon = NULL;

/** Synchronizes application framework and device startup. */
static os_semaphore_t wlan_sem;

extern IotaDaemon* create_daemon_(void);

/**
 * Handles app framework events for early development.
 *
 * Uses the wlan_sem to gate the app_framework_init_ call until enough state is
 * in place to start running the daemon and dependent storage.
 *
 * A production app framework event handler could use similar logic to wait for
 * a suitable initialization point.
 *
 * Importantly, also propagates the device's wifi connectivity state to the
 * libiota daemon to handle network disconnect events.
 */
static int dev_event_handler_(int event, void* data) {
  switch (event) {
    case AF_EVT_WLAN_INIT_DONE: {
      // Connect to wifi if provisioned, or signal the rest of initialization
      // to continue so that iota-connect can be invoked.
      int provisioned = (int)data;
      wmlog(kDevLogger, "provisioned = %d", provisioned);
      if (provisioned) {
        app_sta_start();
      } else {
        os_semaphore_put(&wlan_sem);
      }
      // Initialize cli.
      mw_iota_psm_cli_init(sys_psm_get_handle(), NULL);
      wlan_cli_init();
      break;
    }
    case AF_EVT_NORMAL_CONNECTED: {
      // Notify the daemon that we have connected.  If the initialization has
      // not yet finished, signal that the daemon should start now that the
      // device is connected.
      is_mw_iota_dev_connected = true;
      if (g_iota_daemon != NULL) {
        mw_iota_daemon_set_connected(g_iota_daemon, true);
      }
      // Effect of app_sta_start.
      os_semaphore_put(&wlan_sem);
      break;
    }
    case AF_EVT_NORMAL_CONNECTING:
    // Fall through intended.
    case AF_EVT_NORMAL_LINK_LOST: {
      is_mw_iota_dev_connected = false;
      if (g_iota_daemon != NULL) {
        mw_iota_daemon_set_connected(g_iota_daemon, false);
      }
      if (event != AF_EVT_NORMAL_CONNECTING) {
        // Unblock startup if we fail to connect to the wifi.
        os_semaphore_put(&wlan_sem);
      }
      break;
    }
  }
  return 0;
}

/** Initializes the app_framework. */
static int app_framework_init_() {
  int rv;
  rv = os_semaphore_create(&wlan_sem, "ws");
  if (rv < 0) {
    return rv;
  }
  // Consume initial put.
  os_semaphore_get(&wlan_sem, OS_WAIT_FOREVER);

  rv = app_psm_init();
  if (rv < 0) {
    return rv;
  }

  rv = app_framework_start(dev_event_handler_);
  if (rv < 0) {
    return rv;
  }

  /** Blocks for wifi initialization. */
  rv = os_semaphore_get(&wlan_sem, os_msec_to_ticks(5000));

  sysinfo_init();
  return rv;
}

static void cli_wifi_connect_(int argc, char** argv) {
  if (argc < 2) {
    wmlog_e(kDevLogger, "Expected ssid");
    return;
  }

  struct wlan_network wlan_config = (struct wlan_network){
      .name = "target", .ip = {.ipv4.addr_type = ADDR_TYPE_DHCP},
  };

  strcpy(wlan_config.ssid, argv[1]);

  if (argc > 2) {
    wmlog(kDevLogger, "Trying to connect w/WPA2");
    // global_network_config.security.type = WLAN_SECURITY_WILDCARD;
    wlan_config.security.type = WLAN_SECURITY_WPA2;
    strcpy(wlan_config.security.psk, argv[2]);
    wlan_config.security.psk_len = strlen(argv[2]);
  }

  wmlog(kDevLogger, "connecting to : %s", argv[1]);
  app_sta_save_network_and_start(&wlan_config);
}

void cli_register_(int argc, char** argv) {
  if (g_iota_daemon == NULL) {
    wmlog_e(kDevLogger, "Daemon not initialized");
    return;
  }

  if (argc != 2) {
    wmlog_e(kDevLogger, "Expected registration token");
    return;
  }

  wmlog(kDevLogger, "Registering with ticket %s", argv[1]);
  IotaStatus status = mw_iota_daemon_register(g_iota_daemon, argv[1]);
  wmlog(kDevLogger, "Registration success=%d status_code=%d",
        is_iota_status_success(status), status);
}

void cli_wipeout_(int argc, char** argv) {
  if (g_iota_daemon == NULL) {
    wmlog_e(kDevLogger, "Daemon not initialized");
    return;
  }

  wmlog(kDevLogger, "Wiping out all settings");
  iota_weave_cloud_wipeout(g_iota_daemon->cloud);
  wmlog(kDevLogger, "Cloud settings cleared");
}

void cli_daemon_create_(int argc, char** argv) {
  if (g_iota_daemon == NULL) {
    wmlog(kDevLogger, "Creating the Iota daemon");
    mw_iota_daemon_create_and_run(create_daemon_);
  } else {
    wmlog(kDevLogger, "Iota daemon is already running");
  }
}

void cli_daemon_destroy_(int argc, char** argv) {
  if (g_iota_daemon != NULL) {
    wmlog(kDevLogger, "Destroying the Iota daemon");
    mw_iota_daemon_destroy(g_iota_daemon);
    g_iota_daemon = NULL;
  } else {
    wmlog(kDevLogger, "Iota daemon is not running");
  }
}

// Statically declared struct to ensure it is alive for cli interaction.
static struct cli_command dev_cli_commands[] = {
    {.name = "iota-register", .help = "<ticket_id>", .function = cli_register_},
    {.name = "iota-connect",
     .help = "<SSID> [pass phrase]",
     .function = cli_wifi_connect_},
    {.name = "iota-wipeout", .function = cli_wipeout_},
    {.name = "iota-daemon-create", .function = cli_daemon_create_},
    {.name = "iota-daemon-destroy", .function = cli_daemon_destroy_},
};

/** Registers the iota-* cli commands. */
static void dev_cli_() {
  cli_register_commands(dev_cli_commands,
                        sizeof(dev_cli_commands) / sizeof(dev_cli_commands[0]));
}

/** Performs common framework initialization for the development logic. */
void mw_iota_dev_framework_init() {
  app_framework_init_();
  dev_cli_();
}
