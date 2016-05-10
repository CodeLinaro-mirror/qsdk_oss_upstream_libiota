// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_CLOUD_GCM_STATE_MACHINE_H_
#define LIBIOTA_SRC_CLOUD_GCM_STATE_MACHINE_H_

#include "iota/cloud/weave.h"
#include "iota/provider/time.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Returns true if the device is not registered with GCM and should request a
 * new GCM registration ID.
 */
static inline bool iota_gcm_state_should_register(
    IotaGcmStateMachine* gcm_fsm) {
  return gcm_fsm->state == kIotaGcmUnknown;
}

/**
 * Returns true if the device is registered with GCM and should connect to
 * establish the notification channel.
 */
bool iota_gcm_state_should_connect(IotaGcmStateMachine* gcm_fsm,
                                   IotaTimeProvider* time_provider);

/**
 * Sets the state machine to denote that the GCM registration request is
 * pending.
 */
void iota_gcm_state_set_registration_pending(IotaGcmStateMachine* gcm_fsm);

/**
 * Sets the state machine to disconnected.
 */
void iota_gcm_state_set_disconnected(IotaGcmStateMachine* gcm_fsm);

/**
 * Sets the state machine to denote that the GCM connection is pending.
 */
void iota_gcm_state_set_connection_pending(IotaGcmStateMachine* gcm_fsm);

/**
 * Sets the state machine to connected.
 */
void iota_gcm_state_set_connected(IotaGcmStateMachine* gcm_fsm);

/**
 * Sets the state machine to denote that the connection is draining, and the
 * device will soon reconnect to GCM.
 */
void iota_gcm_state_set_connection_draining(IotaGcmStateMachine* gcm_fsm);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_CLOUD_GCM_STATE_MACHINE_H_
