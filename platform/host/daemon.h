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

#ifndef LIBIOTA_PLATFORM_HOST_DAEMON_H_
#define LIBIOTA_PLATFORM_HOST_DAEMON_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

#include "iota/daemon.h"
#include "iota/device.h"
#include "iota/settings.h"
#include "iota/cloud/weave.h"
#include "iota/provider/providers.h"
#include "iota/trait/trait.h"

/**
 * Mallocs and initalizes the host daemon.
 *
 * Copies the provided array and takes ownership of the contained traits.
 * The traits will be alive until iota_daemon_destroy is invoked.
 *
 * The name parameter is used to identify the device settings.
 *
 * Caller maintains ownership of the traits array.
 * Both the name and the oauth2_keys are copied to internal structures.
 */
IotaDaemon* host_iota_daemon_create(IotaTrait** traits,
                                    size_t trait_count,
                                    const char* name,
                                    const IotaDeviceKind device_kind,
                                    const IotaModelManifestId model_manifest_id,
                                    const IotaOauth2Keys* oauth2_keys,
                                    const char* cacert_file);

/**
 * Mallocs and initializes the daemon like host_iota_daemon_create, but uses the
 * providers argument instead of creating the standard set of host-providers.
 *
 * Providers specified via this interface are not automatically destroyed.
 * The oauth2_keys are copied to an internal structure.
 */
IotaDaemon* host_iota_daemon_create_with_providers(
    IotaTrait** traits,
    size_t trait_count,
    const IotaDeviceKind device_kind,
    const IotaModelManifestId model_manifest_id,
    const IotaOauth2Keys* oauth2_keys,
    IotaProviders providers);

/**
 * Returns the daemon device.
 */
IotaDevice* iota_daemon_get_device(IotaDaemon* daemon);

/**
 * Returns the daemon settings.
 */
IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon);

/**
 * Initiates device registration with the provided registration ticket.
 */
void host_iota_daemon_register(
    IotaDaemon* daemon,
    const char* registration_ticket,
    IotaWeaveCloudRegistrationComplete complete_callback,
    void* user_data);

/**
 * Runs the daemon and blocks until the daemon is shutdown.
 */
void host_iota_daemon_run(IotaDaemon* daemon);

/** Terminates the run loop. */
void host_iota_daemon_shutdown(IotaDaemon* daemon);

/**
 * Executes any work that the daemon is aware of.
 */
bool host_iota_daemon_run_once(IotaDaemon* daemon);

/**
 * Destroys the daemon and associated traits.
 */
void host_iota_daemon_destroy(IotaDaemon* daemon);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_HOST_DAEMON_H_
