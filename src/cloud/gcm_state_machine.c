// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/gcm_state_machine.h"

bool iota_gcm_state_should_connect(IotaGcmStateMachine* gcm_fsm,
                                   IotaTimeProvider* time_provider) {
  return gcm_fsm->state == kIotaGcmDisconnected ||
         gcm_fsm->state == kIotaGcmConnectionDraining;
}

void iota_gcm_state_set_registration_pending(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmRegistrationPending;
}

void iota_gcm_state_set_disconnected(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmDisconnected;
  gcm_fsm->queue_desynchronized = true;
}

void iota_gcm_state_set_connection_pending(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmConnectionPending;
}

void iota_gcm_state_set_connected(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmConnected;
}

void iota_gcm_state_set_connection_draining(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmConnectionDraining;
}
