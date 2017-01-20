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
// SOURCE: gwv/goog/traits/device.proto

#include "include/iota/schema/traits/goog_device.h"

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
#include "src/schema/trait.h"
#include "src/schema/command_context.h"

/** Root struct for the GoogDevice trait. */
struct GoogDevice_ {
  IotaTrait base;
  GoogDevice_State state;
  GoogDevice_Handlers handlers;
};

/** GoogDevice specific dispatch method. */
IotaStatus GoogDevice_SetConfig_dispatch_(GoogDevice* self,
                                          IotaTraitCommandContext* command,
                                          IotaBuffer* result_buffer) {
  if (self->handlers.set_config == NULL) {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  GoogDevice_SetConfig_Params params = {};
  GoogDevice_SetConfig_Params_init(&params, NULL, NULL);
  GoogDevice_SetConfig_Results results = {};
  GoogDevice_SetConfig_Results_init(&results, NULL, NULL);
  GoogDevice_Errors error = 0;

  IotaStatus status = GoogDevice_SetConfig_Params_json_decode_callback(
      (const IotaJsonContext*)command, command->parameter_index, &params);
  if (is_iota_status_success(status)) {
    IotaTraitCallbackStatus callback_status =
        self->handlers.set_config(self, &params, &results, &error,
                                  iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status == kIotaTraitCallbackStatusSuccess) {
      // No results map defined for GoogDevice_SetConfig, nothing to encode.
    } else {
      IotaJsonObjectPair values[] = {
          iota_json_object_pair(
              "code", iota_json_string(GoogDevice_Errors_value_to_str(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        status = kIotaStatusTraitErrorEncodingFailure;
      } else {
        status = kIotaStatusTraitCallbackFailure;
      }
    }
  }

  GoogDevice_SetConfig_Params_deinit(&params);
  GoogDevice_SetConfig_Results_deinit(&results);

  return status;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogDevice_destroy_(IotaTrait* self) {
  GoogDevice_destroy((GoogDevice*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogDevice_dispatch_(IotaTrait* self,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result) {
  return GoogDevice_dispatch((GoogDevice*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogDevice_encode_state_(const IotaTrait* self,
                                     IotaJsonValue* state) {
  GoogDevice* trait = (GoogDevice*)self;
  *state = iota_json_object_callback(GoogDevice_State_json_encode_callback,
                                     (void*)(&trait->state));
  return true;
}

static void GoogDevice_on_state_change_(GoogDevice_State* state, void* data) {
  GoogDevice* self = (GoogDevice*)data;
  iota_trait_notify_state_change((IotaTrait*)self);
}

/** IotaTrait vtable for the GoogDevice trait. */
static const IotaTraitVtable kGoogDevice_vtable = {
    .destroy = GoogDevice_destroy_,
    .dispatch = GoogDevice_dispatch_,
    .encode_state = GoogDevice_encode_state_,
};

/** GoogDevice specific create method. */
GoogDevice* GoogDevice_create(const char* name) {
  GoogDevice* self = (GoogDevice*)IOTA_ALLOC(sizeof(GoogDevice));
  assert(self != NULL);

  *self =
      (GoogDevice){.base = iota_trait_create(
                       &kGoogDevice_vtable, kGoogDevice_Id, kGoogDevice_Name,
                       name, iota_json_raw(kGoogDevice_JsonSchema))};

  GoogDevice_State_init(&self->state, GoogDevice_on_state_change_, self);

  return self;
}

/** GoogDevice specific destroy method. */
void GoogDevice_destroy(GoogDevice* self) {
  GoogDevice_State_deinit(&self->state);
  IOTA_FREE(self);
}

/** GoogDevice specific callback setter. */
void GoogDevice_set_callbacks(GoogDevice* self,
                              void* user_data,
                              GoogDevice_Handlers handlers) {
  self->handlers = handlers;
  iota_trait_set_user_data((IotaTrait*)self, user_data);
}

GoogDevice_State* GoogDevice_get_state(GoogDevice* self) {
  return &self->state;
}

/** GoogDevice specific dispatch method. */
IotaStatus GoogDevice_dispatch(GoogDevice* self,
                               IotaTraitCommandContext* command,
                               IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "device.setConfig") ==
      0) {
    return GoogDevice_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogDevice_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"name\": {\"type\": "
    "\"string\"}, \"location\": {\"type\": \"string\"}, \"description\": "
    "{\"type\": \"string\"}}}}, \"state\": {\"name\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"location\": {\"type\": \"string\"}, "
    "\"description\": {\"type\": \"string\", \"isRequired\": true}, "
    "\"serialNumber\": {\"type\": \"string\", \"isRequired\": true}, "
    "\"hardwareId\": {\"type\": \"string\", \"isRequired\": true}, "
    "\"firmwareVersion\": {\"type\": \"string\", \"isRequired\": true}}}";
