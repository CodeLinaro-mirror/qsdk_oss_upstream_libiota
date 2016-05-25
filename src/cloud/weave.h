// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_CLOUD_WEAVE_H_
#define LIBIOTA_SRC_CLOUD_WEAVE_H_

#include "iota/cloud/weave.h"

#include "iota/const_buffer.h"
#include "iota/status.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Returns true if the device is registered and the oauth2 access token has
 * expired.
 */
bool iota_weave_cloud_is_access_expired(IotaWeaveCloud* cloud);

/**
 * Initiates an asynchronous refresh of the oauth access token.  Returns
 * kIotaStatusSuccess if the request was initiated.
 */
IotaStatus iota_weave_cloud_refresh_oauth(IotaWeaveCloud* cloud);

/**
 * Initiates a patch of the command queue status.  Returns
 * kIotaStatusSuccess if the request was initiated.
 */
IotaStatus iota_weave_cloud_dispatch_command_results(IotaWeaveCloud* cloud);

/**
 * Initiates an asynchronous query of the device's command queue.
 *
 * Returns kIotaStatusSuccess if the request was initiated.
 */
IotaStatus iota_weave_cloud_get_command_queue(IotaWeaveCloud* cloud);

/**
 * Encodes the full device definition to the provided buffer.
 */
IotaStatus iota_weave_cloud_encode_full_device_definition(IotaWeaveCloud* cloud,
                                                          IotaBuffer* buffer);

/**
 * Encodes state for all trait changes that came after since_version.
 */
IotaStatus iota_weave_cloud_encode_partial_device_state(
    IotaWeaveCloud* cloud,
    IotaStateVersion since_version,
    IotaBuffer* buffer);

/**
 * Initiates a state update.
 */
IotaStatus iota_weave_cloud_update_device_state(IotaWeaveCloud* cloud);

/**
 * Returns the current state of the IotaWeaveCloud.
 */
static inline IotaWeaveCloudState iota_weave_cloud_get_state(
    IotaWeaveCloud* cloud) {
  return cloud->state;
}

/**
 * Executes the first non-executed commands from the command queue.
 */
IotaStatus iota_weave_cloud_dispatch_from_queue(
    IotaWeaveCloud* cloud,
    const IotaConstBuffer* cloud_command_queue_buf);

/**
 * Executes the command (in JSON form) received via GCM.
 */
IotaStatus iota_weave_cloud_dispatch_from_gcm(
    IotaWeaveCloud* cloud,
    const IotaConstBuffer* command_json);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_CLOUD_WEAVE_H_
