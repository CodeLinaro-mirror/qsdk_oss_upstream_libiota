/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_STATE_MACHINE_H_
#define LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_STATE_MACHINE_H_

#ifdef __cplusplus
extern "C" {
#endif

// TODO(jmccullough): Make this a setting/config/something.
static const int kIotaWeaveCloudCommandQueuePollingIntervalSeconds = 7;

// TODO(jmccullough): Encapsulate the individual state machines.
typedef enum {
  kIotaWeaveCloudStateUnknown = 0,
  kIotaWeaveCloudStateRegistrationFailed = 1,
  kIotaWeaveCloudStateRegistrationStarted = 2,
  kIotaWeaveCloudStateRegistrationFinalizing = 3,
  kIotaWeaveCloudStateRegistrationOAuth = 4,
  kIotaWeaveCloudStateRegistrationComplete = 5,
  kIotaWeaveCloudStateWipeout = 6,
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

typedef enum {
  kIotaWeaveCloudDeviceChannelTypeUnknown = 0,
  kIotaWeaveCloudDeviceChannelTypePull = 1,
  kIotaWeaveCloudDeviceChannelTypeGcm = 2,
} IotaWeaveCloudDeviceChannelType;

typedef struct {
  IotaWeaveCloudCommandQueueFetchState cmdq_fetch_state;
  time_t cmdq_next_poll;
  int64_t fetch_start_ms;
} IotaWeaveCloudCommandQueueStateMachine;

// TODO(jmccullough): Rate-limit.
typedef struct {
  IotaWeaveCloudDeviceState device_state;
  IotaWeaveCloudDeviceChannelType device_channel_type;
  IotaStateVersion pending_state_version;
  IotaStateVersion synced_state_version;
  IotaStateVersion device_channel_state_version;
  int64_t sync_start_ms;
} IotaWeaveCloudDeviceStateMachine;

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_STATE_MACHINE_H_
