// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/weave_command.h"

#include "iota/alloc.h"
#include "iota/json_parser.h"
#include "src/cloud/weave_dispatch.h"
#include "src/cloud/weave_state_machine.h"
#include "src/trait/command_context.h"
#include "src/log.h"

static void iota_weave_local_command_queue_dispatched_init_(
    IotaWeaveLocalCommandQueue* q) {
  for (size_t i = 0; i < IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT; i++) {
    iota_weave_command_init(&q->dispatched_set[i]);
  }
}

IotaWeaveLocalCommandQueue* iota_weave_local_command_queue_create() {
  IotaWeaveLocalCommandQueue* q = (IotaWeaveLocalCommandQueue*)IOTA_ALLOC(
      sizeof(IotaWeaveLocalCommandQueue));
  *q = (IotaWeaveLocalCommandQueue){};
  iota_weave_local_command_queue_dispatched_init_(q);
  return q;
}

void iota_weave_local_command_queue_destroy(IotaWeaveLocalCommandQueue* q) {
  IOTA_FREE(q);
}

bool iota_weave_local_command_queue_has_results_to_send(
    IotaWeaveLocalCommandQueue* q) {
  IotaWeaveCommand* command = iota_weave_local_command_queue_active_command(q);
  if (command->state == kIotaWeaveCommandStateExecuted) {
    return true;
  }

  if (iota_weave_local_command_queue_has_results_pending(q)) {
    return false;
  }

  // If the command returned by iota_weave_local_command_queue_active_command()
  // is not exectued or pending, look for another command that has results to
  // send.
  // TODO(mcolagrosso): Revisit this logic to make it clearer. The purpose is to
  // make this function return true if there is a command in the queue in the
  // kIotaWeaveCommandStateExecuted state, even if it's not pointed to by
  // active_command_index. It might be better to remove active_command_index
  // entirely.
  size_t index = q->active_command_index;
  do {
    if (++index >= IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT) {
      index = 0;
    }
    IotaWeaveCommand* command_slot = &q->dispatched_set[index];
    if (command_slot->state == kIotaWeaveCommandStateExecuted) {
      q->active_command_index = index;
      return true;
    }
  } while (index != q->active_command_index);
  return false;
}

bool iota_weave_local_command_queue_has_results_pending(
    IotaWeaveLocalCommandQueue* q) {
  IotaWeaveCommand* command = iota_weave_local_command_queue_active_command(q);
  return command->state == kIotaWeaveCommandStateExecuted ||
         command->state == kIotaWeaveCommandStatePending;
}

IotaWeaveCommand* iota_weave_local_command_queue_active_command(
    IotaWeaveLocalCommandQueue* q) {
  return &q->dispatched_set[q->active_command_index];
}

IotaStatus iota_weave_local_command_queue_insert_by_command_id(
    IotaWeaveLocalCommandQueue* q,
    IotaConstBuffer* command_id,
    IotaWeaveCommand** out_cmd) {
  // Scan the command set to ensure we haven't seen this command yet.
  for (size_t i = 0; i < IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT; ++i) {
    IotaWeaveCommand* command_slot = &q->dispatched_set[i];
    if (iota_const_buffer_strcmp(command_id, command_slot->id_bytes) == 0) {
      IOTA_LOG_WARN("Command already in queue with id:");
      IOTA_LOG_LINES_WARN(*command_id);
      *out_cmd = command_slot;
      return kIotaStatusWeaveLocalCommandQueueCommandExists;
    }
  }

  // Find a slot for the new command. Try to put it after the last active
  // command, and don't use a slot that is executed or pending.
  size_t index = q->active_command_index;
  do {
    if (++index >= IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT) {
      index = 0;
    }
    IotaWeaveCommand* command_slot = &q->dispatched_set[index];
    if (command_slot->state == kIotaWeaveCommandStateExecuted ||
        command_slot->state == kIotaWeaveCommandStatePending) {
      continue;
    }
    IotaStatus status = iota_weave_command_reset(command_slot, command_id);
    if (!iota_status_is_success(status)) {
      return status;
    }
    q->active_command_index = index;
    *out_cmd = command_slot;
    return kIotaStatusSuccess;
  } while (index != q->active_command_index);

  return kIotaStatusWeaveLocalCommandQueueFull;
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

IotaStatus iota_weave_cloud_command_queue_parse_next(
    IotaWeaveCloud* cloud,
    const IotaConstBuffer* queue_buf,
    IotaTraitCommandContext* command_context) {
  int commands_index = -1;

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, queue_buf);
  if (!iota_status_is_success(tokenize_status)) {
    return tokenize_status;
  }

  // TODO(jmccullough): Array support.
  IotaField fields[] = {
      iota_field_index("commands", &commands_index, kIotaFieldOptional),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  if (!iota_status_is_success(scan_status) || commands_index < 0) {
    IOTA_LOG_INFO("No commands found in queue");
    return kIotaStatusCommandListEmpty;
  } else {
    IOTA_LOG_INFO("command_queue: ");
    IOTA_LOG_LINES_INFO(*queue_buf);
  }

  // Track whether there are multiple commands so that we can follow up after
  // completing the latest outstanding command.
  int first_command_index = -1;
  bool has_multiple_commands = false;
  // Assuming all actual commands will be parented to the array at
  // commands_index.
  for (int i = commands_index + 1; i < json_context.token_count; ++i) {
    if (json_context.tokens[i].parent == commands_index) {
      if (first_command_index >= 0) {
        has_multiple_commands = true;
        break;
      } else {
        first_command_index = i;

        IotaConstBuffer command_json = iota_const_buffer_slice(
            queue_buf, json_context.tokens[first_command_index].start,
            json_context.tokens[first_command_index].end -
                json_context.tokens[first_command_index].start);
        IotaStatus parse_status = iota_trait_command_context_parse_json(
            command_context, &command_json);
        if (!iota_status_is_success(parse_status)) {
          return parse_status;
        }

        // Skip non-"queued" commands.
        if (iota_const_buffer_strcmp(&command_context->queue_state, "queued") !=
            0) {
          first_command_index = -1;
        }
      }
    }
  }

  if (first_command_index >= 0) {
    cloud->command_queue->pending_commands = has_multiple_commands;
    return kIotaStatusSuccess;
  }
  return kIotaStatusCommandListEmpty;
}

void iota_weave_local_command_state_set_sync_required(
    IotaWeaveCommand* command) {
  command->state = kIotaWeaveCommandStateExecuted;
}

void iota_weave_local_command_state_set_pending(
    IotaWeaveCommand* command,
    IotaTimeProvider* time_provider) {
  command->state = kIotaWeaveCommandStatePending;
  command->sync_start_ms = time_provider->get_ticks_ms(time_provider);
}

void iota_weave_local_command_state_set_sync_complete(
    IotaWeaveCommand* command,
    IotaTimeProvider* time_provider) {
  command->state = kIotaWeaveCommandStateComplete;
  iota_weave_cloud_log_timing("CommandPatch", command->sync_start_ms,
                              time_provider);
}

void iota_weave_local_command_state_set_failure_and_force_sync(
    IotaWeaveCommand* command,
    IotaTimeProvider* time_provider) {
  iota_weave_cloud_log_timing("CommandPatch Failure", command->sync_start_ms,
                              time_provider);
  iota_weave_local_command_state_set_sync_required(command);
}
