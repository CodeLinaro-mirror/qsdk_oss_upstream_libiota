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
// SOURCE: gwv/goog/traits/volume_setting.proto

#include "include/iota/schema/traits/goog_volume_setting.h"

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

/** Root struct for the GoogVolumeSetting trait. */
struct GoogVolumeSetting_ {
  IotaTrait base;
  GoogVolumeSetting_State state;
  GoogVolumeSetting_Handlers handlers;
};

/** GoogVolumeSetting specific dispatch method. */
IotaStatus GoogVolumeSetting_SetConfig_dispatch_(
    GoogVolumeSetting* self,
    IotaTraitCommandContext* command,
    IotaTraitDispatchResponse* response) {
  if (self->handlers.set_config == NULL) {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  GoogVolumeSetting_SetConfig_Params params = {};
  GoogVolumeSetting_SetConfig_Params_init(&params, NULL, NULL);
  GoogVolumeSetting_SetConfig_Response set_config_response = {};
  GoogVolumeSetting_SetConfig_Results_init(&set_config_response.result, NULL,
                                           NULL);

  IotaStatus status = GoogVolumeSetting_SetConfig_Params_json_decode_callback(
      (const IotaJsonContext*)command, command->parameter_index, &params);
  if (is_iota_status_success(status)) {
    IotaTraitCallbackStatus callback_status =
        self->handlers.set_config(self, &params, &set_config_response,
                                  iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status == kIotaTraitCallbackStatusSuccess) {
      // No results map defined for GoogVolumeSetting_SetConfig, nothing to
      // encode.
    } else {
      iota_trait_response_error_reset(response);
      response->error.code = set_config_response.error.code;
      strncpy(
          response->error.mnemonic,
          GoogVolumeSetting_Errors_value_to_str(set_config_response.error.code),
          sizeof(response->error.mnemonic));
      status = kIotaStatusTraitCallbackFailure;
    }
  } else {
    iota_trait_response_error_reset(response);
    status = kIotaStatusTraitCallbackFailure;
  }

  GoogVolumeSetting_SetConfig_Params_deinit(&params);

  return status;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogVolumeSetting_destroy_(IotaTrait* self) {
  GoogVolumeSetting_destroy((GoogVolumeSetting*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogVolumeSetting_dispatch_(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaTraitDispatchResponse* response) {
  return GoogVolumeSetting_dispatch((GoogVolumeSetting*)self, command,
                                    response);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogVolumeSetting_encode_state_(const IotaTrait* self,
                                            IotaJsonValue* state) {
  GoogVolumeSetting* trait = (GoogVolumeSetting*)self;
  *state = iota_json_object_callback(
      GoogVolumeSetting_State_json_encode_callback, (void*)(&trait->state));
  return true;
}

static void GoogVolumeSetting_on_state_change_(GoogVolumeSetting_State* state,
                                               void* data) {
  GoogVolumeSetting* self = (GoogVolumeSetting*)data;
  iota_trait_notify_state_change((IotaTrait*)self);
}

/** IotaTrait vtable for the GoogVolumeSetting trait. */
static const IotaTraitVtable kGoogVolumeSetting_vtable = {
    .destroy = GoogVolumeSetting_destroy_,
    .dispatch = GoogVolumeSetting_dispatch_,
    .encode_state = GoogVolumeSetting_encode_state_,
};

/** GoogVolumeSetting specific create method. */
GoogVolumeSetting* GoogVolumeSetting_create(const char* name) {
  GoogVolumeSetting* self =
      (GoogVolumeSetting*)IOTA_ALLOC(sizeof(GoogVolumeSetting));
  assert(self != NULL);

  *self =
      (GoogVolumeSetting){.base = iota_trait_create(
                              &kGoogVolumeSetting_vtable, kGoogVolumeSetting_Id,
                              kGoogVolumeSetting_Name, name,
                              iota_json_raw(kGoogVolumeSetting_JsonSchema))};

  GoogVolumeSetting_State_init(&self->state, GoogVolumeSetting_on_state_change_,
                               self);

  return self;
}

/** GoogVolumeSetting specific destroy method. */
void GoogVolumeSetting_destroy(GoogVolumeSetting* self) {
  GoogVolumeSetting_State_deinit(&self->state);
  IOTA_FREE(self);
}

/** GoogVolumeSetting specific callback setter. */
void GoogVolumeSetting_set_callbacks(GoogVolumeSetting* self,
                                     void* user_data,
                                     GoogVolumeSetting_Handlers handlers) {
  self->handlers = handlers;
  iota_trait_set_user_data((IotaTrait*)self, user_data);
}

GoogVolumeSetting_State* GoogVolumeSetting_get_state(GoogVolumeSetting* self) {
  return &self->state;
}

/** GoogVolumeSetting specific dispatch method. */
IotaStatus GoogVolumeSetting_dispatch(GoogVolumeSetting* self,
                                      IotaTraitCommandContext* command,
                                      IotaTraitDispatchResponse* response) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    iota_trait_response_error_reset(response);
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "volumeSetting.setConfig") == 0) {
    return GoogVolumeSetting_SetConfig_dispatch_(self, command, response);
  }
  iota_trait_response_error_reset(response);
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogVolumeSetting_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"volume\": {\"type\": "
    "\"integer\", \"maximum\": 100, \"minimum\": 0}, \"muted\": {\"type\": "
    "\"boolean\"}}}}, \"state\": {\"volume\": {\"type\": \"integer\", "
    "\"maximum\": 100, \"minimum\": 0, \"isRequired\": true}, \"muted\": "
    "{\"type\": \"boolean\", \"isRequired\": true}}}";
