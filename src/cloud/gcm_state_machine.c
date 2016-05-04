// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/gcm_state_machine.h"

bool iota_gcm_state_should_connect(IotaGcmStateMachine* gcm_fsm,
                                   IotaTimeProvider* time_provider) {
  return gcm_fsm->state == kIotaGcmDisconnected;
}

void iota_gcm_state_registration_pending(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmRegistrationPending;
}

void iota_gcm_state_disconnected(IotaGcmStateMachine* gcm_fsm) {
  gcm_fsm->state = kIotaGcmDisconnected;
}
