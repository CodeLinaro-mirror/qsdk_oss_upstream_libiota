// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_MW302_DAEMON_H_
#define LIBIOTA_PLATFORM_MW302_DAEMON_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

#include "iota/device.h"
#include "iota/settings.h"
#include "iota/cloud/weave.h"
#include "iota/trait/trait.h"

typedef struct IotaDaemon_ IotaDaemon;

/**
 * Mallocs and initalizes the daemon.
 *
 * Copies the provided array and takes ownership of the contained traits.
 * The traits will be alive until iota_daemon_destroy is invoked.
 *
 * Caller maintains ownership of the traits array.
 */
IotaDaemon* iota_daemon_create(IotaTrait** traits,
                               size_t trait_count,
                               const char* name);
/**
 * Runs the daemon in the background until the daemon is shutdown.
 */
void iota_daemon_run_in_background(IotaDaemon* daemon);

/**
 * Initiates device registration with the provided registration ticket.
 */
void iota_daemon_register(IotaDaemon* daemon,
                          const char* registration_ticket,
                          IotaWeaveCloudRegistrationComplete complete_callback,
                          void* user_data);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_MW302_DAEMON_H_
