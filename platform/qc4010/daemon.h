// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_QC_DAEMON_H_
#define LIBIOTA_PLATFORM_QC_DAEMON_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

#include "iota/device.h"
#include "iota/daemon.h"
#include "iota/settings.h"
#include "iota/cloud/weave.h"
#include "iota/trait/trait.h"

#include "threadx/tx_api.h"

typedef IotaDaemon* (*QcIotaDaemonBuilderCallback)(void);

/**
 * Starts a new thread with a healthy stack, invokes the builder, and runs the
 * event loop.
 *
 * This function is guaranteed to block until the builder invocation is
 * complete.
 */
void qc_iota_daemon_create_and_run(QcIotaDaemonBuilderCallback builder);

/**
 * Mallocs and initalizes the daemon.
 *
 * Copies the provided array and takes ownership of the contained traits.
 * The traits will be alive until iota_daemon_destroy is invoked.
 *
 * Caller maintains ownership of the traits array.
 * Both the name and the oauth2_keys are copied to internal structures.
 */
IotaDaemon* qc_iota_daemon_create(IotaTrait **traits,
                                  size_t trait_count,
                                  const char *name,
                                  const IotaDeviceKind device_kind,
                                  const IotaModelManifestId model_manifest_id,
                                  const IotaOauth2Keys *oauth2_keys);

/**
 * Initiates device registration with the provided registration ticket and
 * blocks until completion.
 */
IotaStatus qc_iota_daemon_register(IotaDaemon* daemon,
                                   const char* registration_ticket);

/**
 * Notify the daemon when connectivity changes.
 */
void qc_iota_daemon_set_connected(IotaDaemon* daemon, bool is_connected);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_QC_DAEMON_H_
