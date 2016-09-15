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

#ifndef LIBIOTA_EXAMPLES_QC_COMMON_DEV_FRAMEWORK_H_
#define LIBIOTA_EXAMPLES_QC_COMMON_DEV_FRAMEWORK_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "platform/qc4010/daemon.h"

#include "qcom_cli.h"

#include <stdbool.h>

/*
 * Provides a base development interface for libiota on the qc4010 platform.
 *
 * Provides logic to initialize the framework and block until it is sufficiently
 * initialized.
 *
 * Provides several extra cli commands:
 *   iota-connect <ssid> [<wpa2 passphrase>]
 *   iota-register <registration ticket>
 *   iota-wipeout
 *   iota-debug-stats <time-interval>
 *   iota-daemon-create
 *   iota-daemon-destroy
 *   wmiconfig
 *
 * iota-connect will connect to the specified ssid and save it in storage.
 * Subsequent calls should overwrite the old ssid state.
 *
 * iota-register will initiate device registration with the specified ticket.  A
 * device cannot be re-registered without first clearing the associated
 * registration.
 *
 * iota-wipeout removes all libiota settings and keys. The registration will be
 * cleared.
 *
 * iota-debug-stats periodically prints the available ram at the rate specified
 * in the first argument in milliseconds. A period of zero stops the process.
 *
 * iota-daemon-create initializes and starts the daemon
 *
 * iota-daemon-destroy deallocates and destroys the daemon and its resources.
 *
 * wmiconfig retrieves wireless connection settings and status.
 *
 */

/**
 * Represents the connectivity state for pre-iota daemon initialization network
 * events.
 */
extern bool g_is_qc_iota_dev_connected;

/**
 * Global IotaDaemon pointer for use in the dev framework callbacks.
 */
extern QcIotaDaemon* g_qc_iota_daemon;

/**
 * Application configuration parameters and callback functions
 * registered with the dev framework.
 */
typedef struct {
  console_cmd_t*
      cli_commands;  // Array of application specific cli commands and handlers
  size_t num_commands;  // Number of commands in the cli_commands list.
  QcIotaDaemonBuilderCallback create_daemon;  // Callback function to create a
                                              // daemon with component specific
                                              // traits.
} QcIotaAppConfig;

/**
 * Initializes the qc app framework and blocks for network
 * initialization.
 * @param config contains the application specific configuration
 *               parameters and function callbacks.
 */
void qc_iota_dev_framework_init(QcIotaAppConfig* config);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_EXAMPLES_QC_COMMON_DEV_FRAMEWORK_H_
