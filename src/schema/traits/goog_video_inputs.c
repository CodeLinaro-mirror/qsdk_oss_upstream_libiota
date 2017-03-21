/*
 * Copyright 2017 Google Inc.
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

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/traits/video_inputs.proto

#include "include/iota/schema/traits/goog_video_inputs.h"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/status.h"
#include "jsmn.h"

#include <assert.h>
#include <float.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/log.h"
#include "src/schema/command_context.h"
#include "src/schema/trait.h"

/** Root struct for the GoogVideoInputs trait. */
struct GoogVideoInputs_ {
  IotaTrait base;
  GoogVideoInputs_State state;
  GoogVideoInputs_Handlers handlers;
};

/** GoogVideoInputs specific dispatch method. */
IotaStatus GoogVideoInputs_SetConfig_dispatch_(
    GoogVideoInputs* self,
    IotaTraitCommandContext* command,
    IotaTraitDispatchResponse* response) {
  if (self->handlers.set_config == NULL) {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  GoogVideoInputs_SetConfig_Params params = {};
  GoogVideoInputs_SetConfig_Params_init(&params, NULL, NULL);
  GoogVideoInputs_SetConfig_Response set_config_response = {};
  GoogVideoInputs_SetConfig_Results_init(&set_config_response.result, NULL,
                                         NULL);

  IotaStatus status = GoogVideoInputs_SetConfig_Params_json_decode_callback(
      (const IotaJsonContext*)command, command->parameter_index, &params);
  if (is_iota_status_success(status)) {
    IotaTraitCallbackStatus callback_status =
        self->handlers.set_config(self, &params, &set_config_response,
                                  iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status == kIotaTraitCallbackStatusSuccess) {
      // No results map defined for GoogVideoInputs_SetConfig, nothing to
      // encode.
    } else {
      iota_trait_response_error_reset(response);
      response->error.code = set_config_response.error.code;
      strncpy(
          response->error.mnemonic,
          GoogVideoInputs_Errors_value_to_str(set_config_response.error.code),
          sizeof(response->error.mnemonic));
      status = kIotaStatusTraitCallbackFailure;
    }
  } else {
    iota_trait_response_error_reset(response);
    status = kIotaStatusTraitCallbackFailure;
  }

  GoogVideoInputs_SetConfig_Params_deinit(&params);

  return status;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogVideoInputs_destroy_(IotaTrait* self) {
  GoogVideoInputs_destroy((GoogVideoInputs*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogVideoInputs_dispatch_(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaTraitDispatchResponse* response) {
  return GoogVideoInputs_dispatch((GoogVideoInputs*)self, command, response);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogVideoInputs_encode_state_(const IotaTrait* self,
                                          IotaJsonValue* state) {
  GoogVideoInputs* trait = (GoogVideoInputs*)self;
  *state = iota_json_object_callback(GoogVideoInputs_State_json_encode_callback,
                                     (void*)(&trait->state));
  return true;
}

static void GoogVideoInputs_on_state_change_(GoogVideoInputs_State* state,
                                             void* data) {
  GoogVideoInputs* self = (GoogVideoInputs*)data;
  iota_trait_notify_state_change((IotaTrait*)self);
}

/** IotaTrait vtable for the GoogVideoInputs trait. */
static const IotaTraitVtable kGoogVideoInputs_vtable = {
    .destroy = GoogVideoInputs_destroy_,
    .dispatch = GoogVideoInputs_dispatch_,
    .encode_state = GoogVideoInputs_encode_state_,
};

/** GoogVideoInputs specific create method. */
GoogVideoInputs* GoogVideoInputs_create(const char* name) {
  GoogVideoInputs* self = (GoogVideoInputs*)IOTA_ALLOC(sizeof(GoogVideoInputs));
  assert(self != NULL);

  *self = (GoogVideoInputs){
      .base = iota_trait_create(&kGoogVideoInputs_vtable, kGoogVideoInputs_Id,
                                kGoogVideoInputs_Name, name,
                                iota_json_raw(kGoogVideoInputs_JsonSchema))};

  GoogVideoInputs_State_init(&self->state, GoogVideoInputs_on_state_change_,
                             self);

  return self;
}

/** GoogVideoInputs specific destroy method. */
void GoogVideoInputs_destroy(GoogVideoInputs* self) {
  GoogVideoInputs_State_deinit(&self->state);
  IOTA_FREE(self);
}

/** GoogVideoInputs specific callback setter. */
void GoogVideoInputs_set_callbacks(GoogVideoInputs* self,
                                   void* user_data,
                                   GoogVideoInputs_Handlers handlers) {
  self->handlers = handlers;
  iota_trait_set_user_data((IotaTrait*)self, user_data);
}

GoogVideoInputs_State* GoogVideoInputs_get_state(GoogVideoInputs* self) {
  return &self->state;
}

/** GoogVideoInputs specific dispatch method. */
IotaStatus GoogVideoInputs_dispatch(GoogVideoInputs* self,
                                    IotaTraitCommandContext* command,
                                    IotaTraitDispatchResponse* response) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    iota_trait_response_error_reset(response);
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "videoInputs.setConfig") == 0) {
    return GoogVideoInputs_SetConfig_dispatch_(self, command, response);
  }
  iota_trait_response_error_reset(response);
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogVideoInputs_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"currentInput\": "
    "{\"type\": \"integer\"}, \"inputList\": {\"type\": \"array\", \"items\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"arrayIndex\": {\"type\": \"integer\"}, \"label\": {\"type\": "
    "\"string\"}}, \"required\": [\"arrayIndex\"]}}}}}, \"state\": "
    "{\"currentInput\": {\"type\": \"integer\", \"isRequired\": true}, "
    "\"inputList\": {\"type\": \"array\", \"items\": {\"type\": \"object\", "
    "\"additionalProperties\": false, \"properties\": {\"label\": {\"type\": "
    "\"string\"}, \"supportsLabelWrites\": {\"type\": \"boolean\"}, \"type\": "
    "{\"type\": \"string\", \"enum\": [\"other\", \"component\", "
    "\"composite\", \"dvi\", \"hdmi\", \"rgb\", \"svideo\", \"tuner\", "
    "\"usb\"]}, \"typeIndex\": {\"type\": \"integer\", \"minimum\": 1}}, "
    "\"required\": [\"label\", \"supportsLabelWrites\", \"type\", "
    "\"typeIndex\"]}, \"isRequired\": true}}}";
