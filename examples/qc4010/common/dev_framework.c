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

#include "examples/qc4010/common/dev_framework.h"

// The include files from qcom sdk below should not be reodered as there
// are interdependencies.
#include "qcom_common.h"
#include "qcom_cli.h"
#include "qcom_sntp.h"
#include "qcom_timer.h"
#include "threadxdmn_api.h"
#include "qcom_wps.h"
#include "dsetid.h"

#include "threadx/tx_api.h"

#include "iota/alloc.h"
#include "iota/status.h"
#include "platform/qc4010/qc_log.h"

#include <stdbool.h>

// Console stack and thread related declarations.
static const ULONG kConsolePoolSize = 4 * 1024 + 256;
static const ULONG kConsoleStackSize = 4 * 1024;
static TX_THREAD iota_console_thread_;
static TX_BYTE_POOL iota_console_pool_;

// Timer for logging debug information like memory stats.
static qcom_timer_t debug_timer_;
static bool is_debug_timer_active_ = false;

// Redefine dhcp constant here as inlcuding qcom_internal.h causes compilation
// errors.
static const A_INT32 IP_CONFIG_DHCP = 2;
static const A_UINT8 QCOM_WLAN_LINK_STATE_CONNECTED_STATE = 4;

static const A_INT32 ATH_CIPHER_TYPE_TKIP = 0x04;
static const A_INT32 ATH_CIPHER_TYPE_CCMP = 0x08;
static const A_INT32 ATH_CIPHER_TYPE_WEP = 0x02;
static const A_INT32 ATH_CIPHER_TYPE_NONE = 0x00;

// Preserve connection info for quick reconnect after reset.
static const int kIotaStorageFileNameWifiConfig =
    DSETID_VENDOR_START + kIotaStorageFileNameVendorStart + 1;
A_CHAR last_connect_config[MAX_SSID_LEN + MAX_PASSPHRASE_SIZE + 1];

// Maximum number of retries to connect to APs.
static const int kMaxScanRetryCount = 5;

// Number of seconds to wait for SNTP acquisition before proceeding without
// a time fix
static const int kMaxSntpWaitSeconds = 9;

// IP assigned by DHCP.
static A_INT32 g_iota_ip_address_ = 0;

// Flag indicating network connectivity state.
bool g_is_qc_iota_dev_connected = false;
// Network ID used in iota.
const A_UINT8 g_iota_network_interface_id = 0;
// An internal pointer to communicate with the daemon across callbacks.
QcIotaDaemon* g_qc_iota_daemon = NULL;

// Application configuration parameters and functions.
static QcIotaAppConfig app_config;

// Methods from sdk shell library.
extern void user_pre_init(void);
extern void task_execute_cli_cmd();
extern A_INT32 swat_iwconfig_scan_handle(A_INT32 argc, A_CHAR*);
extern A_INT32 swat_wmiconfig_handle(A_INT32 argc, A_CHAR* argv[]);

// Forward declarations.
static A_INT32 store_wifi_credentials_(void);
static A_INT32 attempt_wifi_reconnect_(void);

void dhcp_success_callback_(A_UINT32 ip, A_UINT32 mask, A_UINT32 gateway) {
  QC_IOTA_LOG("Acquired dhcp");

  if (!g_is_qc_iota_dev_connected) {
    // TODO(borthakur): Need to investigate this ntp solution in terms of
    // security and accuracy.
    QC_IOTA_LOG("Starting SNTP client");
    qcom_enable_sntp_client(1);

    QC_IOTA_LOG("Waiting for time sync");
    tSntpTM now;
    for (int i = 0; i < kMaxSntpWaitSeconds + 1; ++i) {
      qcom_sntp_get_time_of_day(g_iota_network_interface_id, &now);
      if (now.tv_sec > IOTA_BUILD_TIME) {
        A_PRINTF("\n");
        QC_IOTA_LOG("Time acquired %d", now.tv_sec);
        break;
      }
      A_PRINTF(" .");
      if (i == kMaxSntpWaitSeconds) {
        QC_IOTA_LOG("Proceeding without SNTP acquisition...");
        break;
      }
      qcom_thread_msleep(1000);
    }

    qc_iota_daemon_set_connected(g_qc_iota_daemon, true);
    g_is_qc_iota_dev_connected = true;
  } else if (g_iota_ip_address_ != ip) {
    // If we are connected but got a new IP address, reset the connectivity of
    // the daemon, this will force close all connections in the http provider.
    qc_iota_daemon_set_connected(g_qc_iota_daemon, false);
    qc_iota_daemon_set_connected(g_qc_iota_daemon, true);
  }
  g_iota_ip_address_ = ip;
}

// Callback method registered with qcom sdk for wifi connect/disconnect
// status. value=1 means connection was successful, value=0 means failure.
void wifi_connect_callback_(A_UINT8 device_id, A_INT32 value) {
  if (device_id != g_iota_network_interface_id) {
    QC_IOTA_LOG("Unexpected callback for device id %d", (int)device_id);
    return;
  }

  A_UINT8 conn_state;
  if (qcom_get_state(g_iota_network_interface_id, &conn_state) == A_ERROR) {
    QC_IOTA_LOG("unable to get connection state");
    return;
  }

  bool is_connected = (conn_state == QCOM_WLAN_LINK_STATE_CONNECTED_STATE);

  if (g_is_qc_iota_dev_connected == is_connected) {
    // No change in state.
    return;
  }

  if (is_connected) {
    QC_IOTA_LOG("Acquiring DHCP IP address");
    A_UINT32 ip_address, subnet_mask, gateway_ip;
    qcom_dhcpc_register_cb(device_id, dhcp_success_callback_);
    qcom_ipconfig(device_id, IP_CONFIG_DHCP, &ip_address, &subnet_mask,
                  &gateway_ip);
    store_wifi_credentials_();
  } else {
    qc_iota_daemon_set_connected(g_qc_iota_daemon, false);
    g_is_qc_iota_dev_connected = false;
  }
}

void report_mem_stats_(const char* message) {
  QC_IOTA_LOG("Free Mem:\t%d\t%s", qcom_mem_heap_get_free_size(), message);
}

void debug_timer_callback_(unsigned int unknown, void* context) {
  report_mem_stats_("");
}

void daemon_create_and_connect_(void) {
  qc_iota_daemon_create_and_run(app_config.create_daemon);
  attempt_wifi_reconnect_();
}

A_INT32 attempt_wifi_connect_(A_CHAR* ssid, A_CHAR* password) {
  if (qcom_set_ssid(g_iota_network_interface_id, ssid) == A_ERROR) {
    QC_IOTA_LOG("Error on setting ssid to: %s", ssid);
    return A_ERROR;
  }

  A_INT32 wlan_crypt = WLAN_CRYPT_NONE;
  A_INT32 wlan_auth = WLAN_AUTH_NONE;

  qcom_start_scan_params_t params;
  params.forceFgScan = 1;
  params.scanType = WMI_LONG_SCAN;
  params.numChannels = 0;
  params.homeDwellTimeInMs = 0;
  params.forceScanIntervalInMs = 1;

  QCOM_BSS_SCAN_INFO* scanList = NULL;
  uint16_t count = 0;

  int attempt = 0;
  while (attempt++ < kMaxScanRetryCount) {
    if (qcom_set_scan(g_iota_network_interface_id, &params) == A_ERROR) {
      QC_IOTA_LOG("Set scan failure");
      return A_ERROR;
    }
    if (qcom_get_scan(g_iota_network_interface_id, &scanList, &count) ==
        A_ERROR) {
      QC_IOTA_LOG("Get scan failure");
      return A_ERROR;
    }
    if (count > 0) {
      break;
    }
    QC_IOTA_LOG("Unable to find AP, retrying (%d/%d)", attempt,
                kMaxScanRetryCount);
    qcom_thread_msleep(1000);
  }

  if (count <= 0) {
    QC_IOTA_LOG("Unable to find AP with ssid: %s", ssid);
    return A_ERROR;
  }

  QCOM_BSS_SCAN_INFO info = scanList[0];
  QC_IOTA_LOG("Found AP with ssid: %s, rssi: %d", info.ssid, info.rssi);

  if (info.security_enabled) {
    if (!password) {
      QC_IOTA_LOG("AP is secured, passphrase is required.");
      return A_ERROR;
    } else if (info.rsn_auth) {
      wlan_auth = WLAN_AUTH_WPA2_PSK;
      if (info.rsn_cipher & ATH_CIPHER_TYPE_CCMP) {
        wlan_crypt = WLAN_CRYPT_AES_CRYPT;
      } else if (info.rsn_cipher & ATH_CIPHER_TYPE_TKIP) {
        wlan_crypt = WLAN_CRYPT_TKIP_CRYPT;
      }
    } else if (info.wpa_auth) {
      wlan_auth = WLAN_AUTH_WPA_PSK;
      if (info.wpa_cipher & ATH_CIPHER_TYPE_CCMP) {
        wlan_crypt = WLAN_CRYPT_AES_CRYPT;
      } else if (info.wpa_cipher & ATH_CIPHER_TYPE_TKIP) {
        wlan_crypt = WLAN_CRYPT_TKIP_CRYPT;
      }
    } else {
      wlan_auth = WLAN_AUTH_NONE;
      wlan_crypt = WLAN_CRYPT_WEP_CRYPT;
    }
  }

  if (password &&
      qcom_sec_set_passphrase(g_iota_network_interface_id, password) ==
          A_ERROR) {
    QC_IOTA_LOG("Unable to set passphrase");
    return A_ERROR;
  }

  if (qcom_sec_set_auth_mode(g_iota_network_interface_id, wlan_auth) ==
      A_ERROR) {
    QC_IOTA_LOG("Unable to set authentication mode");
    return A_ERROR;
  }

  if (wlan_crypt == WLAN_CRYPT_WEP_CRYPT &&
      (qcom_sec_set_wepkey(g_iota_network_interface_id, 1, password) ==
           A_ERROR ||
       qcom_sec_set_wepkey_index(g_iota_network_interface_id, 1) == A_ERROR ||
       qcom_sec_set_wep_mode(g_iota_network_interface_id, 2) == A_ERROR)) {
    QC_IOTA_LOG("Unable to set WEP encryption mode and parameters");
    return A_ERROR;
  } else if (qcom_sec_set_encrypt_mode(g_iota_network_interface_id,
                                       wlan_crypt) == A_ERROR) {
    QC_IOTA_LOG("Unable to set encryption mode");
    return A_ERROR;
  }

  if (qcom_set_connect_callback(g_iota_network_interface_id,
                                wifi_connect_callback_) == A_ERROR) {
    QC_IOTA_LOG("Connect callback registration failed");
    return A_ERROR;
  }

  size_t password_length = (password) ? strlen(password) : 0;
  strncpy(last_connect_config, ssid, MAX_SSID_LEN);
  last_connect_config[MAX_SSID_LEN] = 0;
  strncpy(last_connect_config + MAX_SSID_LEN + 1, (password) ? password : "",
          password_length);
  last_connect_config[MAX_SSID_LEN + 1 + password_length] = 0;

  QC_IOTA_LOG("connecting to : %s", ssid);
  if ((qcom_commit(g_iota_network_interface_id) == A_ERROR)) {
    QC_IOTA_LOG("Could not connect to: %s", ssid);
    return A_ERROR;
  }

  return A_OK;
}

A_INT32 cli_connect_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc < 2) {
    QC_IOTA_LOG("Expected ssid");
    return A_ERROR;
  }
  A_CHAR* ssid = argv[1];
  A_CHAR* password = (argc > 2) ? argv[2] : NULL;
  return attempt_wifi_connect_(ssid, password);
}

// Register with weave server.
A_INT32 cli_register_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc != 2) {
    QC_IOTA_LOG("Expected registration token");
    return A_ERROR;
  }

  QC_IOTA_LOG("Registering with ticket %s", argv[1]);
  IotaStatus status = qc_iota_daemon_register(g_qc_iota_daemon, argv[1]);
  QC_IOTA_LOG("Registration success=%d status_code=%d",
              is_iota_status_success(status), status);

  return A_OK;
}

// Wipeout state and settings.
A_INT32 cli_wipeout_(A_INT32 argc, A_CHAR* argv[]) {
  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;

  if (g_qc_iota_daemon == NULL) {
    QC_IOTA_LOG("Daemon not initialized");
    return A_ERROR;
  }

  QC_IOTA_LOG("Wiping out state and settings");
  iota_weave_cloud_wipeout(daemon->cloud);

  if (daemon->providers.storage) {
    daemon->providers.storage->clear(daemon->providers.storage);
  }
  QC_IOTA_LOG("Wipeout complete");
}

// Display debug stats. argv[1] contains the periodicity of debug stats
// output. A periodicity of 0 means stop stats display.
A_INT32 cli_debug_stats_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc != 2) {
    QC_IOTA_LOG("Expected periodicity in milliseconds");
    return A_ERROR;
  }

  int periodicity = atoi(argv[1]);

  if (is_debug_timer_active_) {
    qcom_timer_stop(&debug_timer_);
    qcom_timer_delete(&debug_timer_);
    is_debug_timer_active_ = false;
  }

  if (periodicity == 0) {
    QC_IOTA_LOG("Stopped debug stats");
    return A_OK;
  }

  if (qcom_timer_init(&debug_timer_, debug_timer_callback_, NULL, periodicity,
                      PERIODIC) != 0) {
    QC_IOTA_LOG("Failed to create debug timer");
    return A_ERROR;
  }
  if (qcom_timer_start(&debug_timer_) != 0) {
    QC_IOTA_LOG("Failed to start debug timer");
    return A_ERROR;
  }
  is_debug_timer_active_ = true;

  QC_IOTA_LOG("Enabled debug stats with periodicity %d ms", periodicity);
  report_mem_stats_("");
}

A_INT32 cli_daemon_create_(A_INT32 argc, A_CHAR* argv[]) {
  if (g_qc_iota_daemon == NULL) {
    QC_IOTA_LOG("Creating the Iota daemon");
    daemon_create_and_connect_();
  } else {
    QC_IOTA_LOG("Iota daemon is already running");
    return A_ERROR;
  }
  return A_OK;
}

A_INT32 cli_daemon_destroy_(A_INT32 argc, A_CHAR* argv[]) {
  if (g_qc_iota_daemon != NULL) {
    QC_IOTA_LOG("Destroying the Iota daemon");
    qc_iota_daemon_destroy(g_qc_iota_daemon);
    g_qc_iota_daemon = NULL;
  } else {
    QC_IOTA_LOG("Iota daemon is not running");
    return A_ERROR;
  }
  return A_OK;
}

static console_cmd_t dev_cli_commands[] = {
    {.name = (A_CHAR*)"wmiconfig",
     .description = (A_CHAR*)"wmiconfig <cmd> <args>",
     .execute = swat_wmiconfig_handle},
    {.name = (A_CHAR*)"iota-connect",
     .description =
         (A_CHAR*)"iota-connect <ssid> <passphrase>: connect to wifi AP",
     .execute = cli_connect_},
    {.name = (A_CHAR*)"iota-register",
     .description =
         (A_CHAR*)"iota-register <ticket_id>: register with weave server",
     .execute = cli_register_},
    {.name = (A_CHAR*)"iota-wipeout",
     .description = (A_CHAR*)"iota-wipeout: wipeout all settings and keys",
     .execute = cli_wipeout_},
    {.name = (A_CHAR*)"iota-debug-stats",
     .description = (A_CHAR*)"iota-debug-stats <periodicity in ms>: print RAM "
                             "stats. Periodicity of 0 implies stop.",
     .execute = cli_debug_stats_},
    {.name = (A_CHAR*)"iota-daemon-create",
     .description = (A_CHAR*)"iota-daemon-create: initialize and start the "
                             "daemon.",
     .execute = cli_daemon_create_},
    {.name = (A_CHAR*)"iota-daemon-destroy",
     .description = (A_CHAR*)"iota-daemon-destroy: kill the daemon and "
                             "deallocate its resources.",
     .execute = cli_daemon_destroy_},
};

A_INT32 attempt_wifi_reconnect_(void) {
  if (g_qc_iota_daemon == NULL) {
    QC_IOTA_LOG("Daemon not initialized");
    return A_ERROR;
  }

  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;
  size_t length;

  if (daemon->providers.storage) {
    if (daemon->providers.storage->get(
            daemon->providers.storage, kIotaStorageFileNameWifiConfig,
            (uint8_t*)last_connect_config, sizeof(last_connect_config),
            &length) != kIotaStatusSuccess) {
      QC_IOTA_LOG("Previous wifi configuration not present");
      return A_ERROR;
    }
    return attempt_wifi_connect_(last_connect_config,
                                 last_connect_config + MAX_SSID_LEN + 1);
  }

  return A_ERROR;
}

A_INT32 store_wifi_credentials_(void) {
  if (g_qc_iota_daemon == NULL) {
    QC_IOTA_LOG("Daemon not initialized");
    return A_ERROR;
  }

  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;

  if (daemon->providers.storage) {
    QC_IOTA_LOG("Saving connection info");
    if (daemon->providers.storage->put(
            daemon->providers.storage, kIotaStorageFileNameWifiConfig,
            (uint8_t*)last_connect_config,
            sizeof(last_connect_config)) != kIotaStatusSuccess) {
      QC_IOTA_LOG("Connection info could not be saved");
      return A_ERROR;
    }
  }

  return A_OK;
}

// Set up Iota console.
void iota_console_setup(ULONG thread_context) {
  user_pre_init();
  qcom_enable_print(1);

  report_mem_stats_("iota app start");

  console_setup();

  console_reg_cmds(dev_cli_commands,
                   sizeof(dev_cli_commands) / sizeof(dev_cli_commands[0]));
  if (app_config.num_commands) {
    console_reg_cmds(app_config.cli_commands, app_config.num_commands);
  }

  report_mem_stats_("Iota dev framework initialized");

  daemon_create_and_connect_();
  task_execute_cli_cmd(); /* Never returns */
}

void qc_iota_dev_framework_init(QcIotaAppConfig* config) {
  if (tx_byte_pool_create(&iota_console_pool_, "iota console pool",
                          TX_POOL_CREATE_DYNAMIC,
                          kConsolePoolSize) != TX_SUCCESS) {
    QC_IOTA_LOG("Error creating console byte pool");
    return;
  }

  {
    CHAR* thread_stack;
    if (tx_byte_allocate(&iota_console_pool_, (VOID**)&thread_stack,
                         kConsoleStackSize, TX_NO_WAIT) != TX_SUCCESS) {
      QC_IOTA_LOG("Error allocating console stack");
      return;
    }

    // deep copy the application configuration.
    int cli_command_size_in_bytes =
        sizeof(console_cmd_t) * config->num_commands;
    app_config = (QcIotaAppConfig){
        .create_daemon = config->create_daemon,
        .num_commands = config->num_commands,
        .cli_commands = IOTA_ALLOC(cli_command_size_in_bytes),
    };
    if (app_config.cli_commands == NULL) {
      QC_IOTA_LOG("Failed to allocate application configuration");
      return;
    }
    A_MEMCPY(app_config.cli_commands, config->cli_commands,
             cli_command_size_in_bytes);

    if (tx_thread_create(&iota_console_thread_, "iota console thread",
                         iota_console_setup, 0, thread_stack, kConsoleStackSize,
                         16, 16, 4, TX_AUTO_START) != TX_SUCCESS) {
      QC_IOTA_LOG("Error creating console thread");
      return;
    }
  }

  cdr_threadx_thread_init();
}
