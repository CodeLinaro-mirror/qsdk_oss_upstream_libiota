// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/cloud/weave_command.h"

#include "iota/alloc.h"

IotaWeaveLocalCommandQueue* iota_weave_local_command_queue_create() {
  IotaWeaveLocalCommandQueue* q = (IotaWeaveLocalCommandQueue*)IOTA_ALLOC(
      sizeof(IotaWeaveLocalCommandQueue));
  *q = (IotaWeaveLocalCommandQueue){};
  iota_weave_command_init(&q->active_command);
  return q;
}

void iota_weave_local_command_queue_destroy(IotaWeaveLocalCommandQueue* q) {
  IOTA_FREE(q);
}

bool iota_weave_local_command_queue_has_results_to_send(
    IotaWeaveLocalCommandQueue* q) {
  return q->active_command.state == kIotaWeaveCommandStateExecuted;
}

bool iota_weave_local_command_queue_has_results_pending(
    IotaWeaveLocalCommandQueue* q) {
  return q->active_command.state == kIotaWeaveCommandStateExecuted ||
         q->active_command.state == kIotaWeaveCommandStatePending;
}

void iota_weave_command_init(IotaWeaveCommand* cmd) {
  *cmd = (IotaWeaveCommand){};

  // Ensure space for \0 characters.
  cmd->id_buf =
      iota_buffer((uint8_t*)cmd->id_bytes, 0, sizeof(cmd->id_bytes) - 1);
  cmd->result_buf = iota_buffer((uint8_t*)cmd->result_bytes, 0,
                                sizeof(cmd->result_bytes) - 1);
}

IotaStatus iota_weave_command_reset(IotaWeaveCommand* cmd,
                                    const IotaConstBuffer* id_buf) {
  cmd->state = kIotaWeaveCommandStateExecuted;
  cmd->status = kIotaStatusUnknown;
  iota_buffer_reset(&cmd->id_buf);
  iota_buffer_reset(&cmd->result_buf);

  if (!iota_buffer_append_const_buffer(&cmd->id_buf, id_buf)) {
    return kIotaStatusCommandIdTooLong;
  }

  return kIotaStatusSuccess;
}
