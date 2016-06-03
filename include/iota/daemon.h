// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_DAEMON_H_
#define LIBIOTA_INCLUDE_IOTA_DAEMON_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/device.h"
#include "iota/settings.h"
#include "iota/cloud/weave.h"
#include "iota/provider/providers.h"
#include "iota/trait/gen/goog_device.h"

typedef struct {
  IotaDevice* device;
  IotaSettings settings;
  IotaWeaveCloud cloud;
  IotaProviders providers;
} IotaDaemon;

/**
 * Returns the daemon device.
 */
IotaDevice* iota_daemon_get_device(IotaDaemon* daemon);

/**
 * Returns the daemon settings.
 */
IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon);

/**
 * Returns the IotaWeaveCloud instance of the daemon.
 */
IotaWeaveCloud* iota_daemon_get_weave_cloud(IotaDaemon* daemon);

/**
 * Returns that GoogDevice that manages name/location/etc.
 */
GoogDevice* iota_daemon_get_goog_device(IotaDaemon* daemon);

/**
 * Frees all state associated with the platform specific _create call.
 */
void iota_daemon_destroy(IotaDaemon* daemon);

/**
 * Saves the device state with the storage provider.  This method is not
 * required, and the settings can be restored by vendor-specific methods.
 */
IotaStatus iota_daemon_read_device_state(IotaDaemon* daemon,
                                         GoogDevice_State* state);

/**
 * Restores the device state from the storage provider.
 */
IotaStatus iota_daemon_write_device_state(IotaDaemon* daemon,
                                          const GoogDevice_State* state);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_HOST_DAEMON_H_
