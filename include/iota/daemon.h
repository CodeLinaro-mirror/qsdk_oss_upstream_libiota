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

#ifndef LIBIOTA_INCLUDE_IOTA_DAEMON_H_
#define LIBIOTA_INCLUDE_IOTA_DAEMON_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/device.h"
#include "iota/settings.h"
#include "iota/cloud/weave.h"
#include "iota/provider/providers.h"

typedef struct {
  IotaDevice* device;
  IotaSettings settings;
  IotaWeaveCloud* cloud;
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
 * Frees all state associated with the platform specific _create call.
 */
void iota_daemon_destroy(IotaDaemon* daemon);

/**
 * Sets platform information.
 */
void iota_daemon_set_platform_info(const char* platform_name,
                                   const char* sdk_version);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_DAEMON_H_
