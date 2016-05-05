// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/weave_dispatch.h"

#include <string.h>

#include "src/log.h"
#include "src/trait/command_context.h"

static IotaStatus iota_weave_dispatch_internal_(
    IotaDevice* device,
    const IotaConstBuffer* command_json,
    IotaWeaveCommand* command) {
  IotaTraitCommandContext cmd_ctx;
  IotaStatus parse_status =
      iota_trait_command_context_parse_json(&cmd_ctx, command_json);

  if (!iota_status_is_success(parse_status)) {
    return parse_status;
  }

  IotaStatus command_reset_status =
      iota_weave_command_reset(command, &cmd_ctx.command_id);
  if (!iota_status_is_success(command_reset_status)) {
    return command_reset_status;
  }

  const size_t trait_count = iota_device_get_trait_count(device);
  for (size_t i = 0; i < trait_count; ++i) {
    IotaTrait* trait = iota_device_get_trait(device, i);
    if (iota_const_buffer_strcmp(&cmd_ctx.component_name,
                                 iota_trait_get_name(trait)) == 0) {
      return iota_trait_dispatch_command(trait, &cmd_ctx, &command->result_buf);
    }
  }

  return kIotaStatusCommandComponentNotFound;
}

IotaStatus iota_weave_dispatch(IotaDevice* device,
                               const IotaConstBuffer* command_json,
                               IotaWeaveCommand* command) {
  return command->status =
             iota_weave_dispatch_internal_(device, command_json, command);
}
