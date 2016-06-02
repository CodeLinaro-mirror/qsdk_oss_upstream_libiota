// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_EXAMPLES_MW302_COMMON_DEV_FRAMEWORK_H_
#define LIBIOTA_EXAMPLES_MW302_COMMON_DEV_FRAMEWORK_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#include "platform/mw302/daemon.h"

/*
 * Provides a base development interface for libiota on the mw302 platform.
 *
 * Provides logic to initialize the framework and block until it is sufficiently
 * initialized.
 *
 * Provides two extra cli commands:
 *   iota-connect <ssid> [<wpa2 passphrase>]
 *   iota-register <registration ticket>
 *
 * iota-connect will connect to the specified ssid and save it in storage.
 * Subsequent calls should overwrite the old ssid state.
 *
 * iota-register will initiate device registration with the specified ticket.  A
 * device cannot be re-registered without first clearing the associated
 * registration.
 */

/**
 * Represents the connectivity state for pre-iota daemon initialization network
 * events.
 */
extern bool is_mw_iota_dev_connected;

/**
 * Global IotaDaemon pointer for use in the dev framework callbacks.
 */
extern IotaDaemon* g_iota_daemon;

/**
 * Initializes the mw app framework and blocks for network initialization.
 */
void mw_iota_dev_framework_init();

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_EXAMPLES_MW302_COMMON_DEV_FRAMEWORK_H_
