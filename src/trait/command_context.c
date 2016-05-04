// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/json_parser.h"
#include "src/jsmn_utils.h"
#include "src/trait/command_context.h"

#include "src/log.h"

static IotaStatus get_names_(IotaTraitCommandContext* ctx) {
  IotaField fields[] = {
      iota_field_byte_array("id", &ctx->command_id, kIotaFieldRequired),
      iota_field_byte_array("component", &ctx->component_name,
                            kIotaFieldRequired),
      iota_field_byte_array("name", &ctx->command_name, kIotaFieldRequired),
      iota_field_index("parameters", &ctx->parameter_index, kIotaFieldRequired),
  };

  return iota_scan_json(&ctx->json_context, fields,
                        iota_field_count(sizeof(fields)), 0);
}

IotaStatus iota_trait_command_context_parse_json(
    IotaTraitCommandContext* command_context,
    const IotaConstBuffer* command_json) {
  *command_context = (IotaTraitCommandContext){};
  IotaStatus status =
      iota_tokenize_json(&command_context->json_context, command_json);

  if (!iota_status_is_success(status)) {
    return status;
  }

  IotaStatus name_status = get_names_(command_context);
  if (!iota_status_is_success(name_status)) {
    return kIotaStatusCommandParseFailure;
  }

  return kIotaStatusSuccess;
}
