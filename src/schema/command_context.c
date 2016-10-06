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

#include "iota/json_parser.h"
#include "src/schema/command_context.h"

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
