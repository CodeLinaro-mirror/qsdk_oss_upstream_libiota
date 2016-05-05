// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_COMMAND_H_
#define LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_COMMAND_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"

typedef enum {
  kIotaWeaveCommandStateUnknown = 0,
  kIotaWeaveCommandStateExecuted = 1,
  kIotaWeaveCommandStatePending = 2,
  kIotaWeaveCommandStateComplete = 3,
} IotaWeaveCommandState;

typedef struct {
  char id_bytes[128];
  char result_bytes[512];
  IotaBuffer id_buf;
  IotaBuffer result_buf;
  IotaWeaveCommandState state;
  IotaStatus status;
} IotaWeaveCommand;

typedef struct {
  IotaWeaveCommand active_command;
  // True if there are more commands following the active command and we want to
  // rush the next command queue fetch.
  bool pending_commands;
} IotaWeaveLocalCommandQueue;

/** Allocates and initializes a command queue. */
IotaWeaveLocalCommandQueue* iota_weave_local_command_queue_create();

/** Destroys the command queue. */
void iota_weave_local_command_queue_destroy(IotaWeaveLocalCommandQueue* q);

/** Returns true if a command has completed but not synced with the cloud. */
bool iota_weave_local_command_queue_has_results_to_send(
    IotaWeaveLocalCommandQueue* q);

/**
 * Returns true if a command has completed and has not finished syncing with
 * the cloud.
 */
bool iota_weave_local_command_queue_has_results_pending(
    IotaWeaveLocalCommandQueue* q);

/**
 * Initializes an individual command.
 */
void iota_weave_command_init(IotaWeaveCommand* cmd);

/**
 * Resets the command to have the id from id_buf and sets the state to executed.
 */
IotaStatus iota_weave_command_reset(IotaWeaveCommand* cmd,
                                    const IotaConstBuffer* id_buf);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CLOUD_WEAVE_COMMAND_H_
