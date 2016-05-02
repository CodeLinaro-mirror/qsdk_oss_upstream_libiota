// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave_command.h"

#include <stdlib.h>

IotaWeaveCommandQueue* iota_weave_command_queue_create() {
  IotaWeaveCommandQueue* q =
      (IotaWeaveCommandQueue*)malloc(sizeof(IotaWeaveCommandQueue));
  *q = (IotaWeaveCommandQueue){};
  iota_weave_command_init(&q->active_command);
  return q;
}

void iota_weave_command_queue_destroy(IotaWeaveCommandQueue* q) {
  free(q);
}

bool iota_weave_command_queue_has_results_to_send(IotaWeaveCommandQueue* q) {
  return q->active_command.state == kIotaWeaveCommandStateExecuted;
}

bool iota_weave_command_queue_has_results_pending(IotaWeaveCommandQueue* q) {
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
  iota_buffer_reset(&cmd->id_buf);
  iota_buffer_reset(&cmd->result_buf);

  if (!iota_buffer_append_const_buffer(&cmd->id_buf, id_buf)) {
    return kIotaStatusCommandIdTooLong;
  }

  return kIotaStatusSuccess;
}
