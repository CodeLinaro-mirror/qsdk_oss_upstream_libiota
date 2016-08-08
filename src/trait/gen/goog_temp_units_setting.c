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

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/temp_units_setting.proto

#include "iota/trait/gen/goog_temp_units_setting.h"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/status.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the GoogTempUnitsSetting trait. */
struct GoogTempUnitsSetting_ {
  IotaTrait base;
  GoogTempUnitsSetting_State state;
  GoogTempUnitsSetting_Handlers handlers;
  GoogTempUnitsSetting_Subtraits subtraits;
};

/** Convert a GoogTempUnitsSetting_Errors enum value to a string. */
const char* GoogTempUnitsSetting_Errors_value_to_str(
    GoogTempUnitsSetting_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    case 3:
      return "invalidValue";
    default:
      return "unknown";
  }
}

/** Convert a GoogTempUnitsSetting_Errors enum string to a value. */
GoogTempUnitsSetting_Errors GoogTempUnitsSetting_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogTempUnitsSetting_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "invalidValue") == 0) {
    return GoogTempUnitsSetting_ERROR_INVALID_VALUE;
  }
  return (GoogTempUnitsSetting_Errors)0;
}

/** Convert a GoogTempUnitsSetting_TemperatureUnits enum value to a string. */
const char* GoogTempUnitsSetting_TemperatureUnits_value_to_str(
    GoogTempUnitsSetting_TemperatureUnits value) {
  switch (value) {
    case 1:
      return "farenheit";
    case 2:
      return "celsius";
    default:
      return "unknown";
  }
}

/** Convert a GoogTempUnitsSetting_TemperatureUnits enum string to a value. */
GoogTempUnitsSetting_TemperatureUnits
GoogTempUnitsSetting_TemperatureUnits_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "farenheit") == 0) {
    return GoogTempUnitsSetting_TEMPERATURE_UNITS_FARENHEIT;
  }
  if (iota_const_buffer_strcmp(buffer, "celsius") == 0) {
    return GoogTempUnitsSetting_TEMPERATURE_UNITS_CELSIUS;
  }
  return (GoogTempUnitsSetting_TemperatureUnits)0;
}

/**
 * Decode a GoogTempUnitsSetting_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogTempUnitsSetting_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempUnitsSetting_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("units", (int*)(&obj->units), kIotaFieldRequired,
                      (EnumParserCallback)
                          GoogTempUnitsSetting_TemperatureUnits_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** GoogTempUnitsSetting specific dispatch method. */
IotaStatus GoogTempUnitsSetting_SetConfig_dispatch_(
    GoogTempUnitsSetting* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result_buffer) {
  GoogTempUnitsSetting_SetConfig_Params params = {};
  GoogTempUnitsSetting_SetConfig_Results results = {};
  GoogTempUnitsSetting_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogTempUnitsSetting_SetConfig_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!is_iota_status_success(status)) {
      return status;
    }

    IotaTraitCallbackStatus callback_status =
        self->handlers.set_config(self, &params, &results, &error,
                                  iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status != kIotaTraitCallbackStatusSuccess) {
      IotaJsonObjectPair values[] = {
          iota_json_object_pair(
              "code", iota_json_string(
                          GoogTempUnitsSetting_Errors_value_to_str(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        return kIotaStatusTraitErrorEncodingFailure;
      }
      return kIotaStatusTraitCallbackFailure;
    } else {
      // No results
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  return kIotaStatusSuccess;
}

/** Iota JSON Encoder callback for GoogTempUnitsSetting_State. */
bool GoogTempUnitsSetting_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempUnitsSetting_State* obj =
      (const GoogTempUnitsSetting_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "units",
      iota_json_string(
          GoogTempUnitsSetting_TemperatureUnits_value_to_str(obj->units)));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogTempUnitsSetting_State object from a tokenized JSON buffer.
 */
IotaStatus GoogTempUnitsSetting_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempUnitsSetting_State* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("units", (int*)(&obj->units), kIotaFieldRequired,
                      (EnumParserCallback)
                          GoogTempUnitsSetting_TemperatureUnits_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogTempUnitsSetting_destroy_(IotaTrait* self) {
  GoogTempUnitsSetting_destroy((GoogTempUnitsSetting*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogTempUnitsSetting_dispatch_(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result) {
  return GoogTempUnitsSetting_dispatch((GoogTempUnitsSetting*)self, command,
                                       result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogTempUnitsSetting_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogTempUnitsSetting* trait = (GoogTempUnitsSetting*)self;
  return GoogTempUnitsSetting_State_json_encode_callback_(
      context, (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogTempUnitsSetting_get_subtrait_(const IotaTrait* self,
                                                     size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogTempUnitsSetting trait. */
static const IotaTraitVtable kGoogTempUnitsSetting_vtable = {
    .destroy = GoogTempUnitsSetting_destroy_,
    .dispatch = GoogTempUnitsSetting_dispatch_,
    .get_subtrait = GoogTempUnitsSetting_get_subtrait_,
    .encode_state = GoogTempUnitsSetting_encode_state_,
};

/** GoogTempUnitsSetting specific create method. */
GoogTempUnitsSetting* GoogTempUnitsSetting_create(const char* name,
                                                  void* user_data) {
  GoogTempUnitsSetting* self =
      (GoogTempUnitsSetting*)IOTA_ALLOC(sizeof(GoogTempUnitsSetting));
  assert(self != NULL);

  *self = (GoogTempUnitsSetting){
      .base = iota_trait_create(
          &kGoogTempUnitsSetting_vtable, name, "tempUnitsSetting",
          iota_json_raw(kGoogTempUnitsSetting_JsonSchema), user_data)};

  return self;
}

/** GoogTempUnitsSetting specific destroy method. */
void GoogTempUnitsSetting_destroy(GoogTempUnitsSetting* self) {
  IOTA_FREE(self);
}

/** GoogTempUnitsSetting specific callback setter. */
void GoogTempUnitsSetting_set_callbacks(
    GoogTempUnitsSetting* self,
    GoogTempUnitsSetting_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogTempUnitsSetting_State* a,
                      const GoogTempUnitsSetting_State* b) {
  if (a->units != b->units) {
    return false;
  }
  return true;
}

void GoogTempUnitsSetting_set_state(GoogTempUnitsSetting* self,
                                    const GoogTempUnitsSetting_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogTempUnitsSetting_get_state(GoogTempUnitsSetting* self,
                                    GoogTempUnitsSetting_State* state) {
  *state = self->state;
}

/** GoogTempUnitsSetting specific dispatch method. */
IotaStatus GoogTempUnitsSetting_dispatch(GoogTempUnitsSetting* self,
                                         IotaTraitCommandContext* command,
                                         IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "tempUnitsSetting.setConfig") == 0) {
    return GoogTempUnitsSetting_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogTempUnitsSetting_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"units\": {\"type\": "
    "\"string\", \"enum\": [\"farenheit\", \"celsius\"]}}}}, \"state\": "
    "{\"units\": {\"type\": \"string\", \"enum\": [\"farenheit\", "
    "\"celsius\"], \"isRequired\": true}}}";
