// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/json_parser.h"
#include "src/trait/command_context.h"

#include "src/log.h"

IotaStatus iota_trait_command_context_parse_json(
    IotaTraitCommandContext* command_context,
    const IotaConstBuffer* command_json) {
  *command_context = (IotaTraitCommandContext){};
  IotaStatus status =
      iota_tokenize_json(&command_context->json_context, command_json);

  if (!is_iota_status_success(status)) {
    return status;
  }

  IotaField fields[] = {
      iota_field_byte_array("id", &command_context->command_id,
                            kIotaFieldRequired),
      iota_field_byte_array("component", &command_context->component_name,
                            kIotaFieldRequired),
      iota_field_byte_array("name", &command_context->command_name,
                            kIotaFieldRequired),
      iota_field_byte_array("state", &command_context->queue_state,
                            kIotaFieldRequired),
      iota_field_index("parameters", &command_context->parameter_index,
                       kIotaFieldRequired),
  };

  IotaStatus name_status =
      iota_scan_json(&command_context->json_context, fields,
                     iota_field_count(sizeof(fields)), 0);
  if (!is_iota_status_success(name_status)) {
    return kIotaStatusCommandParseFailure;
  }

  return kIotaStatusSuccess;
}
