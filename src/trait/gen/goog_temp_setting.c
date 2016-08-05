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
// SOURCE: gwv/goog/component/temp_setting.proto

#include "iota/trait/gen/goog_temp_setting.h"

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

/** Root struct for the GoogTempSetting trait. */
struct GoogTempSetting_ {
  IotaTrait base;
  GoogTempSetting_State state;
  GoogTempSetting_Handlers handlers;
  GoogTempSetting_Subtraits subtraits;
};

/** Convert a GoogTempSetting_Errors enum value to a string. */
const char* GoogTempSetting_Errors_value_to_str(GoogTempSetting_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    case 2:
      return "valueOutOfRange";
    case 4:
      return "invalidState";
    default:
      return "unknown";
  }
}

/** Convert a GoogTempSetting_Errors enum string to a value. */
GoogTempSetting_Errors GoogTempSetting_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogTempSetting_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "valueOutOfRange") == 0) {
    return GoogTempSetting_ERROR_VALUE_OUT_OF_RANGE;
  }
  if (iota_const_buffer_strcmp(buffer, "invalidState") == 0) {
    return GoogTempSetting_ERROR_INVALID_STATE;
  }
  return (GoogTempSetting_Errors)0;
}

/**
 * Decode a GoogTempSetting_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogTempSetting_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempSetting_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_float("degreesCelsius", &obj->degrees_celsius,
                       kIotaFieldRequired, 0, 1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** GoogTempSetting specific dispatch method. */
IotaStatus GoogTempSetting_SetConfig_dispatch_(GoogTempSetting* self,
                                               IotaTraitCommandContext* command,
                                               IotaBuffer* result_buffer) {
  GoogTempSetting_SetConfig_Params params = {};
  GoogTempSetting_SetConfig_Results results = {};
  GoogTempSetting_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogTempSetting_SetConfig_Params_jsmn_decode_(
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
              "code",
              iota_json_string(GoogTempSetting_Errors_value_to_str(error))),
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

/** Iota JSON Encoder callback for GoogTempSetting_State. */
bool GoogTempSetting_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempSetting_State* obj = (const GoogTempSetting_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("degreesCelsius",
                               iota_json_float(obj->degrees_celsius));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("minimumDegreesCelsius",
                               iota_json_float(obj->minimum_degrees_celsius));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("maximumDegreesCelsius",
                               iota_json_float(obj->maximum_degrees_celsius));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogTempSetting_State object from a tokenized JSON buffer.
 */
IotaStatus GoogTempSetting_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempSetting_State* obj) {
  IotaField config_params_table[] = {
      iota_field_float("degreesCelsius", &obj->degrees_celsius,
                       kIotaFieldRequired, 0, 1),
      iota_field_float("minimumDegreesCelsius", &obj->minimum_degrees_celsius,
                       kIotaFieldRequired, 0, 1),
      iota_field_float("maximumDegreesCelsius", &obj->maximum_degrees_celsius,
                       kIotaFieldRequired, 0, 1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogTempSetting_destroy_(IotaTrait* self) {
  GoogTempSetting_destroy((GoogTempSetting*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogTempSetting_dispatch_(IotaTrait* self,
                                            IotaTraitCommandContext* command,
                                            IotaBuffer* result) {
  return GoogTempSetting_dispatch((GoogTempSetting*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogTempSetting_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogTempSetting* trait = (GoogTempSetting*)self;
  return GoogTempSetting_State_json_encode_callback_(context,
                                                     (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogTempSetting_get_subtrait_(const IotaTrait* self,
                                                size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogTempSetting trait. */
static const IotaTraitVtable kGoogTempSetting_vtable = {
    .destroy = GoogTempSetting_destroy_,
    .dispatch = GoogTempSetting_dispatch_,
    .get_subtrait = GoogTempSetting_get_subtrait_,
    .encode_state = GoogTempSetting_encode_state_,
};

/** GoogTempSetting specific create method. */
GoogTempSetting* GoogTempSetting_create(const char* name, void* user_data) {
  GoogTempSetting* self = (GoogTempSetting*)IOTA_ALLOC(sizeof(GoogTempSetting));
  assert(self != NULL);

  *self = (GoogTempSetting){
      .base = iota_trait_create(&kGoogTempSetting_vtable, name, "tempSetting",
                                iota_json_raw(kGoogTempSetting_JsonSchema),
                                user_data)};

  return self;
}

/** GoogTempSetting specific destroy method. */
void GoogTempSetting_destroy(GoogTempSetting* self) {
  IOTA_FREE(self);
}

/** GoogTempSetting specific callback setter. */
void GoogTempSetting_set_callbacks(GoogTempSetting* self,
                                   GoogTempSetting_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogTempSetting_State* a,
                      const GoogTempSetting_State* b) {
  if (a->degrees_celsius != b->degrees_celsius) {
    return false;
  }
  if (a->minimum_degrees_celsius != b->minimum_degrees_celsius) {
    return false;
  }
  if (a->maximum_degrees_celsius != b->maximum_degrees_celsius) {
    return false;
  }
  return true;
}

void GoogTempSetting_set_state(GoogTempSetting* self,
                               const GoogTempSetting_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogTempSetting_get_state(GoogTempSetting* self,
                               GoogTempSetting_State* state) {
  *state = self->state;
}

/** GoogTempSetting specific dispatch method. */
IotaStatus GoogTempSetting_dispatch(GoogTempSetting* self,
                                    IotaTraitCommandContext* command,
                                    IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "tempSetting.setConfig") == 0) {
    return GoogTempSetting_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogTempSetting_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"degreesCelsius\": "
    "{\"type\": \"number\"}}}}, \"state\": {\"degreesCelsius\": {\"type\": "
    "\"number\", \"isRequired\": true}, \"minimumDegreesCelsius\": {\"type\": "
    "\"number\"}, \"maximumDegreesCelsius\": {\"type\": \"number\"}}}";
