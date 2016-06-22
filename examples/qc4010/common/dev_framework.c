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

// The include files from qcom sdk below should not be reodered as there
// are interdependencies.

#include "qcom_common.h"
#include "qcom_cli.h"
#include "qcom_sntp.h"
#include "threadxdmn_api.h"
#include "qcom_wps.h"

#include "threadx/tx_api.h"

#include "iota/status.h"
#include "platform/qc4010/qc_log.h"

#include <stdbool.h>

// Console stack and thread related declarations.
static const ULONG kConsolePoolSize = 4 * 1024 + 256;
static const ULONG kConsoleStackSize = 4 * 1024;
static TX_THREAD iota_console_thread_;
static TX_BYTE_POOL iota_console_pool_;

// Redefine dhcp constant here as inlcuding qcom_internal.h causes compilation
// errors.
static const A_INT32 IP_CONFIG_DHCP = 2;

// Flag indicating that iota-start has been called.
static bool is_qc_iota_daemon_started_ = false;

// Flag indicating network connectivity state.
bool g_is_qc_iota_dev_connected = false;
// Network ID used in iota.
const A_UINT8 g_iota_network_interface_id = 0;

// Methods from sdk shell library.
extern void user_pre_init(void);
extern void task_execute_cli_cmd();
extern A_INT32 swat_iwconfig_scan_handle(A_INT32 argc, A_CHAR*);
extern A_INT32 swat_wmiconfig_handle(A_INT32 argc, A_CHAR* argv[]);

// Methods for accessing daemon, demon.h cannot be directly included here
// due to time_t redefinition.
extern void start_iota_daemon();
extern IotaStatus call_iota_register();
void set_iota_connected_state(bool is_connected);

// Callback method registered with qcom sdk for wifi connect/disconnect
// status. value=1 means connection was successful, value=0 means failure.
void wifi_connect_callback_(A_UINT8 device_id, A_INT32 value) {
  bool is_connected = (value == 0) ? false : true;

  if (is_connected) {
    QC_IOTA_LOG("Acquiring DHCP IP address");
    A_UINT32 ip_address, subnet_mask, gateway_ip;
    qcom_ipconfig(device_id, IP_CONFIG_DHCP, &ip_address, &subnet_mask,
                  &gateway_ip);
  }

  if (is_qc_iota_daemon_started_) {
    set_iota_connected_state(is_connected);
  }
}

// Attempt connection to a specified to wifi.
A_INT32 cli_connect_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc < 2) {
    QC_IOTA_LOG("Expected ssid");
    return A_ERROR;
  }
  A_CHAR* ssid = argv[1];

  if (qcom_set_ssid(g_iota_network_interface_id, ssid) == A_ERROR) {
    QC_IOTA_LOG("Error on setting ssid to: %s", ssid);
    return A_ERROR;
  }

  if (qcom_set_connect_callback(g_iota_network_interface_id,
                                wifi_connect_callback_) == A_ERROR) {
    QC_IOTA_LOG("Connect callback registration failed");
    return A_ERROR;
  }

  if (argc > 2) {
    QC_IOTA_LOG("Trying to connect w/WPA2");
    if (qcom_sec_set_passphrase(g_iota_network_interface_id, argv[2]) ==
        A_ERROR) {
      QC_IOTA_LOG("Unable to set passphrase");
      return A_ERROR;
    }
  }

  QC_IOTA_LOG("connecting to : %s", ssid);
  if ((qcom_commit(g_iota_network_interface_id) == A_ERROR)) {
    QC_IOTA_LOG("Could not connect to: %s", ssid);
    return A_ERROR;
  }

  return A_OK;
}

// Register with weave server.
A_INT32 cli_register_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc != 2) {
    QC_IOTA_LOG("Expected registration token");
    return A_ERROR;
  }

  if (!is_qc_iota_daemon_started_) {
    QC_IOTA_LOG("Call iota-start after acquiring IP address");
    return A_ERROR;
  }

  QC_IOTA_LOG("Registering with ticket %s", argv[1]);
  IotaStatus status = call_iota_register(argv[1]);
  QC_IOTA_LOG("Registration success=%d status_code=%d",
              is_iota_status_success(status), status);

  return A_OK;
}

// Start the sntp client and set appropriate wifi state with daemon.
// This step is not automatic after wifi connect callback because IP
// address acquisition is completed in the background with no callbacks
// indicating success or failure.
// TODO(borthakur): Need to investigate this ntp solution in terms of
// security and accuracy.
A_INT32 cli_start_(A_INT32 argc, A_CHAR* argv[]) {
  QC_IOTA_LOG("Starting SNTP client");
  qcom_enable_sntp_client(1);
  set_iota_connected_state(true);
  is_qc_iota_daemon_started_ = true;

  return A_OK;
}

static console_cmd_t dev_cli_commands[] = {
    {.name = (A_CHAR*)"iota-connect",
     .description = (A_CHAR*)"iota-connect <ssid> <passphrase>",
     .execute = cli_connect_},
    {.name = (A_CHAR*)"iota-register",
     .description = (A_CHAR*)"iota-register <ticket_id>",
     .execute = cli_register_},
    {.name = (A_CHAR*)"iota-start",
     .description = (A_CHAR*)"iota-start",
     .execute = cli_start_},
    {.name = (A_CHAR*)"wmiconfig",
     .description = (A_CHAR*)"wmiconfig <cmd> <args>",
     .execute = swat_wmiconfig_handle},
};

// Set up Iota console.
void iota_console_setup(ULONG which_thread) {
  user_pre_init();
  qcom_enable_print(1);

  console_setup();
  console_reg_cmds(dev_cli_commands,
                   sizeof(dev_cli_commands) / sizeof(dev_cli_commands[0]));

  QC_IOTA_LOG("Iota dev framework initialized");

  start_iota_daemon();
  task_execute_cli_cmd(); /* Never returns */
}

void qc_iota_dev_framework_init(void) {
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

    if (tx_thread_create(&iota_console_thread_, "iota console thread",
                         iota_console_setup, 0, thread_stack, kConsoleStackSize,
                         16, 16, 4, TX_AUTO_START) != TX_SUCCESS) {
      QC_IOTA_LOG("Error creating console thread");
      return;
    }
  }

  cdr_threadx_thread_init();
}
