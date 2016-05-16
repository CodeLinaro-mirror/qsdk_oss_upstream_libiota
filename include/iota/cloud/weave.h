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
#include "iota/state_version.h"
#include "iota/status.h"
#include "iota/cloud/gcm_state_machine.h"
#include "iota/cloud/weave_command.h"
#include "iota/cloud/weave_state_machine.h"
#include "iota/provider/httpc.h"
#include "iota/provider/time.h"

typedef struct IotaWeaveCloud_ IotaWeaveCloud;

typedef void (*IotaWeaveCloudRegistrationComplete)(IotaWeaveCloud* cloud,
                                                   IotaStatus status,
                                                   void* data);

struct IotaWeaveCloud_ {
  IotaWeaveCloudState state;
  IotaWeaveCloudOAuthState oauth_state;

  IotaWeaveCloudCommandQueueStateMachine cmdq_fsm;
  IotaWeaveCloudDeviceStateMachine device_fsm;
  IotaGcmStateMachine gcm_fsm;

  IotaSettings* settings;
  IotaDevice* device;
  IotaHttpClientProvider* httpc;
  IotaTimeProvider* time;

  IotaWeaveLocalCommandQueue* command_queue;

  IotaHttpBackoffState oauth_backoff;
  IotaHttpBackoffState weave_backoff;
  // Track device state separately from the rest of weave.
  IotaHttpBackoffState device_state_backoff;
  IotaHttpBackoffState gcm_backoff;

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
 * Returns true if the device thinks it is registered in the cloud.
 */
static inline bool iota_weave_cloud_is_registered(IotaWeaveCloud* cloud) {
  return cloud->state == kIotaWeaveCloudStateRegistrationComplete;
}


#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_H_
