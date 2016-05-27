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

void iota_daemon_destroy(IotaDaemon* daemon);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_HOST_DAEMON_H_
