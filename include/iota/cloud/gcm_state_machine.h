
// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_CLOUD_GCM_STATE_MACHINE_H_
#define LIBIOTA_INCLUDE_IOTA_CLOUD_GCM_STATE_MACHINE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/config.h"

typedef enum {
  kIotaGcmUnknown = 0,
  kIotaGcmRegistrationPending = 1,
  kIotaGcmDisconnected = 2,
  kIotaGcmConnectionPending = 3,
  kIotaGcmConnected = 4,
  kIotaGcmConnectionDraining = 5,
} IotaGcmState;

typedef struct {
  IotaGcmState state;
  // References the most recent http request initiated for the gcm hanging get
  // to identify stale/drained connections.
  uint16_t current_request_id;
  // Set if gcm and the command queue are in an unknown synchronization state
  // due to startup or local command queue overflow.  The queue will be
  // desynchronized on startup, on disconnect, or on command queue overflow.
  bool queue_desynchronized;
  // We will resynchronize when the command queue is in steady state and the
  // latest notification matches the last command executed.  We track the last
  // command_id notified while in the desynchronized state.
  char latest_notified_command_id[IOTA_WEAVE_COMMAND_ID_SIZE];
} IotaGcmStateMachine;

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CLOUD_GCM_STATE_MACHINE_H_
