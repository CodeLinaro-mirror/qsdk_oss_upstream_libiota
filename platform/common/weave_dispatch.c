// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave_dispatch.h"

#include <string.h>

#include "src/log.h"
#include "src/trait/command_context.h"

IotaStatus iota_weave_dispatch(IotaDevice* device,
                               const IotaConstBuffer* command_json,
                               IotaBuffer* result_buffer) {
  IotaTraitCommandContext cmd_ctx;
  IotaStatus parse_status =
      iota_trait_command_context_parse_json(&cmd_ctx, command_json);

  if (!iota_status_is_success(parse_status)) {
    return parse_status;
  }

  const size_t trait_count = iota_device_get_trait_count(device);
  for (size_t i = 0; i < trait_count; ++i) {
    IotaTrait* trait = iota_device_get_trait(device, i);
    if (iota_const_buffer_strcmp(&cmd_ctx.component_name,
                                 iota_trait_get_name(trait)) == 0) {
      return iota_trait_dispatch_command(trait, &cmd_ctx, result_buffer);
    }
  }

  return kIotaStatusCommandComponentNotFound;
}
