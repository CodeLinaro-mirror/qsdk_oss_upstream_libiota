
// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_CLOUD_GCM_STATE_MACHINE_H_
#define LIBIOTA_INCLUDE_IOTA_CLOUD_GCM_STATE_MACHINE_H_

#ifdef __cplusplus
extern "C" {
#endif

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
  // due to startup or local command queue overflow.
  bool queue_desynchronized;
} IotaGcmStateMachine;

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CLOUD_GCM_STATE_MACHINE_H_
