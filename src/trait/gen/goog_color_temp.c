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
// SOURCE: gwv/goog/component/color_temp.proto

#include "iota/trait/gen/goog_color_temp.h"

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

/** Root struct for the GoogColorTemp trait. */
struct GoogColorTemp_ {
  IotaTrait base;
  GoogColorTemp_State state;
  GoogColorTemp_Handlers handlers;
  GoogColorTemp_Subtraits subtraits;
};

/** Convert a GoogColorTemp_Errors enum value to a string. */
const char* GoogColorTemp_Errors_value_to_str(GoogColorTemp_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    case 2:
      return "valueOutOfRange";
    default:
      return "unknown";
  }
}

/** Convert a GoogColorTemp_Errors enum string to a value. */
GoogColorTemp_Errors GoogColorTemp_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogColorTemp_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "valueOutOfRange") == 0) {
    return GoogColorTemp_ERROR_VALUE_OUT_OF_RANGE;
  }
  return (GoogColorTemp_Errors)0;
}

/**
 * Decode a GoogColorTemp_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogColorTemp_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogColorTemp_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_integer("colorTemp", &obj->color_temp, kIotaFieldRequired,
                         INT32_MIN, INT32_MAX),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** GoogColorTemp specific dispatch method. */
IotaStatus GoogColorTemp_SetConfig_dispatch_(GoogColorTemp* self,
                                             IotaTraitCommandContext* command,
                                             IotaBuffer* result_buffer) {
  GoogColorTemp_SetConfig_Params params = {};
  GoogColorTemp_SetConfig_Results results = {};
  GoogColorTemp_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogColorTemp_SetConfig_Params_jsmn_decode_(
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
              iota_json_string(GoogColorTemp_Errors_value_to_str(error))),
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

/** Iota JSON Encoder callback for GoogColorTemp_State. */
bool GoogColorTemp_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorTemp_State* obj = (const GoogColorTemp_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("colorTemp", iota_json_int32(obj->color_temp));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("minColorTemp",
                               iota_json_int32(obj->min_color_temp));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("maxColorTemp",
                               iota_json_int32(obj->max_color_temp));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorTemp_State object from a tokenized JSON buffer.
 */
IotaStatus GoogColorTemp_State_jsmn_decode_(const IotaJsonContext* json_context,
                                            size_t parent_token,
                                            GoogColorTemp_State* obj) {
  IotaField config_params_table[] = {
      iota_field_integer("colorTemp", &obj->color_temp, kIotaFieldRequired,
                         INT32_MIN, INT32_MAX),
      iota_field_integer("minColorTemp", &obj->min_color_temp,
                         kIotaFieldRequired, INT32_MIN, INT32_MAX),
      iota_field_integer("maxColorTemp", &obj->max_color_temp,
                         kIotaFieldRequired, INT32_MIN, INT32_MAX),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogColorTemp_destroy_(IotaTrait* self) {
  GoogColorTemp_destroy((GoogColorTemp*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogColorTemp_dispatch_(IotaTrait* self,
                                          IotaTraitCommandContext* command,
                                          IotaBuffer* result) {
  return GoogColorTemp_dispatch((GoogColorTemp*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogColorTemp_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogColorTemp* trait = (GoogColorTemp*)self;
  return GoogColorTemp_State_json_encode_callback_(context,
                                                   (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogColorTemp_get_subtrait_(const IotaTrait* self,
                                              size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogColorTemp trait. */
static const IotaTraitVtable kGoogColorTemp_vtable = {
    .destroy = GoogColorTemp_destroy_,
    .dispatch = GoogColorTemp_dispatch_,
    .get_subtrait = GoogColorTemp_get_subtrait_,
    .encode_state = GoogColorTemp_encode_state_,
};

/** GoogColorTemp specific create method. */
GoogColorTemp* GoogColorTemp_create(const char* name, void* user_data) {
  GoogColorTemp* self = (GoogColorTemp*)IOTA_ALLOC(sizeof(GoogColorTemp));
  assert(self != NULL);

  *self =
      (GoogColorTemp){.base = iota_trait_create(
                          &kGoogColorTemp_vtable, name, "colorTemp",
                          iota_json_raw(kGoogColorTemp_JsonSchema), user_data)};

  return self;
}

/** GoogColorTemp specific destroy method. */
void GoogColorTemp_destroy(GoogColorTemp* self) {
  IOTA_FREE(self);
}

/** GoogColorTemp specific callback setter. */
void GoogColorTemp_set_callbacks(GoogColorTemp* self,
                                 GoogColorTemp_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogColorTemp_State* a,
                      const GoogColorTemp_State* b) {
  if (a->color_temp != b->color_temp) {
    return false;
  }
  if (a->min_color_temp != b->min_color_temp) {
    return false;
  }
  if (a->max_color_temp != b->max_color_temp) {
    return false;
  }
  return true;
}

void GoogColorTemp_set_state(GoogColorTemp* self,
                             const GoogColorTemp_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogColorTemp_get_state(GoogColorTemp* self, GoogColorTemp_State* state) {
  *state = self->state;
}

/** GoogColorTemp specific dispatch method. */
IotaStatus GoogColorTemp_dispatch(GoogColorTemp* self,
                                  IotaTraitCommandContext* command,
                                  IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "colorTemp.setConfig") ==
      0) {
    return GoogColorTemp_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogColorTemp_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"colorTemp\": "
    "{\"type\": \"integer\"}}}}, \"state\": {\"colorTemp\": {\"type\": "
    "\"integer\", \"isRequired\": true}, \"minColorTemp\": {\"type\": "
    "\"integer\", \"isRequired\": true}, \"maxColorTemp\": {\"type\": "
    "\"integer\", \"isRequired\": true}}}";
