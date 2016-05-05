// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_H_
#define LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/device.h"
#include "iota/http_util.h"
#include "iota/settings.h"
#include "iota/status.h"
#include "iota/cloud/weave_command.h"
#include "iota/provider/httpc.h"
#include "iota/provider/time.h"

// TODO(jmccullough): Make this a setting/config/something.
static const int kIotaWeaveCloudCommandQueuePollingIntervalSeconds = 7;

typedef struct IotaWeaveCloud_ IotaWeaveCloud;

typedef void (*IotaWeaveCloudRegistrationComplete)(IotaWeaveCloud* cloud,
                                                   IotaStatus status,
                                                   void* data);

// TODO(jmccullough): Encapsulate the individual state machines.
typedef enum {
  kIotaWeaveCloudStateUnknown = 0,
  kIotaWeaveCloudStateRegistrationFailed = 1,
  kIotaWeaveCloudStateRegistrationStarted = 2,
  kIotaWeaveCloudStateRegistrationFinalizing = 3,
  kIotaWeaveCloudStateRegistrationOAuth = 4,
  kIotaWeaveCloudStateRegistrationComplete = 5,
} IotaWeaveCloudState;

typedef enum {
  kIotaWeaveCloudOAuthStateUnknown = 0,
  kIotaWeaveCloudOAuthStateExpired = 1,
  kIotaWeaveCloudOAuthStatePending = 2,
  kIotaWeaveCloudOAuthStateReady = 3,
} IotaWeaveCloudOAuthState;

typedef enum {
  kIotaWeaveCloudCommandQueueFetchStateUnknown = 0,
  kIotaWeaveCloudCommandQueueFetchStatePending = 1,
  kIotaWeaveCloudCommandQueueFetchStateComplete = 2,
} IotaWeaveCloudCommandQueueFetchState;

typedef enum {
  kIotaWeaveCloudDeviceStateUnknown = 0,
  kIotaWeaveCloudDeviceStateFullSyncPending = 1,
  kIotaWeaveCloudDeviceStateFullSyncComplete = 2,
  kIotaWeaveCloudDeviceStatePending = 3,
  kIotaWeaveCloudDeviceStateComplete = 4,
} IotaWeaveCloudDeviceState;

struct IotaWeaveCloud_ {
  IotaWeaveCloudState state;
  IotaWeaveCloudOAuthState oauth_state;

  IotaWeaveCloudCommandQueueFetchState cmdq_fetch_state;
  time_t cmdq_next_poll;

  IotaWeaveCloudDeviceState device_state;
  IotaStateVersion pending_state_version;
  IotaStateVersion synced_state_version;

  IotaSettings* settings;
  IotaDevice* device;
  IotaHttpClientProvider* httpc;
  IotaTimeProvider* time;

  IotaWeaveLocalCommandQueue* command_queue;

  IotaHttpBackoffState oauth_backoff;
  IotaHttpBackoffState weave_backoff;

  IotaWeaveCloudRegistrationComplete registration_callback;
  void* registration_data;
};

/** Returns an initialized cloud weave instance. */
IotaWeaveCloud iota_weave_cloud(IotaSettings* settings,
                                IotaDevice* device,
                                IotaHttpClientProvider* httpc,
                                IotaTimeProvider* time);

/** Destroys any allocated objects in the instance. */
void iota_weave_cloud_destroy(IotaWeaveCloud* cloud);

/**
 * Executes the weave cloud state machine.
 *
 * If the device is not registered, no actions are taken.
 *
 * If OAuth is expired, the OAuth token is refreshed.
 *
 * If the command queue has not been fetched, it is retrieved from the server.
 */
bool iota_weave_cloud_run_once(IotaWeaveCloud* cloud);

/**
 * Initiates registration.  The non-null callback will be invoked on success or
 * failure.
 */
void iota_weave_cloud_register(IotaWeaveCloud* cloud,
                               const char* registration_token,
                               IotaWeaveCloudRegistrationComplete callback,
                               void* callback_data);

/**
 * Returns the current state of the IotaWeaveCloud.
 */
static inline IotaWeaveCloudState iota_weave_cloud_get_state(
    IotaWeaveCloud* cloud) {
  return cloud->state;
}

/**
 * Returns true if the device thinks it is registered in the cloud.
 */
static inline bool iota_weave_cloud_is_registered(IotaWeaveCloud* cloud) {
  return cloud->state == kIotaWeaveCloudStateRegistrationComplete;
}

/**
 * Returns true if the device is registered and the oauth2 access token has
 * expired.
 */
bool iota_weave_cloud_is_access_expired(IotaWeaveCloud* cloud);

/**
 * Returns true if the device should poll the command queue based on the polling
 * interval and other configuration.  Predicated on the device being registered
 * and oauth being up to date.
 */
bool iota_weave_cloud_should_poll_command_queue(IotaWeaveCloud* cloud);

/**
 * Returns true if the device state should be updated based on whether it is up
 * to date for this boot or the device state has changed.
 */
bool iota_weave_cloud_should_update_device_state(IotaWeaveCloud* cloud);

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
 * Encodes the full device state to the provided buffer.
 */
IotaStatus iota_weave_cloud_encode_full_device_state(IotaWeaveCloud* cloud,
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

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_H_
