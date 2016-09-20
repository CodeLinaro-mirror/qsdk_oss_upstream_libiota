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
// SOURCE: gwv/goog/traits/color_xy.proto

#include "iota/trait/gen/goog_color_xy.h"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/status.h"

#include <assert.h>
#include <float.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "src/trait/trait.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the GoogColorXy trait. */
struct GoogColorXy_ {
  IotaTrait base;
  GoogColorXy_State state;
  GoogColorXy_Handlers handlers;
};

/** Convert a GoogColorXy_Errors enum value to a string. */
const char* GoogColorXy_Errors_value_to_str(GoogColorXy_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    case 2:
      return "valueOutOfRange";
    default:
      return "unknown";
  }
}

/** Convert a GoogColorXy_Errors enum string to a value. */
GoogColorXy_Errors GoogColorXy_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogColorXy_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "valueOutOfRange") == 0) {
    return GoogColorXy_ERROR_VALUE_OUT_OF_RANGE;
  }
  return (GoogColorXy_Errors)0;
}

/**
 * Iota JSON Encoder callback for the GoogColorXy_ColorCoordinate object.
 */
bool GoogColorXy_ColorCoordinate_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXy_ColorCoordinate* obj =
      (const GoogColorXy_ColorCoordinate*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("colorY", iota_json_float(obj->color_y));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("colorX", iota_json_float(obj->color_x));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorXy_ColorCoordinate object from a tokenized JSON buffer.
 */
IotaStatus GoogColorXy_ColorCoordinate_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogColorXy_ColorCoordinate* obj) {
  IotaField config_params_table[] = {
      iota_field_float("colorY", &obj->color_y, kIotaFieldRequired, 0.0, 1.0),
      iota_field_float("colorX", &obj->color_x, kIotaFieldRequired, 0.0, 1.0),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/**
 * Decode a GoogColorXy_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogColorXy_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogColorXy_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      // TODO(rginda): Decode nested struct color_setting as
      // GoogColorXy_ColorCoordinate.

  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** GoogColorXy specific dispatch method. */
IotaStatus GoogColorXy_SetConfig_dispatch_(GoogColorXy* self,
                                           IotaTraitCommandContext* command,
                                           IotaBuffer* result_buffer) {
  GoogColorXy_SetConfig_Params params = {};
  GoogColorXy_SetConfig_Results results = {};
  GoogColorXy_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogColorXy_SetConfig_Params_jsmn_decode_(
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
              "code", iota_json_string(GoogColorXy_Errors_value_to_str(error))),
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

/** Iota JSON Encoder callback for GoogColorXy_State. */
bool GoogColorXy_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXy_State* obj = (const GoogColorXy_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "colorCapRed", iota_json_object_callback(
                         GoogColorXy_ColorCoordinate_json_encode_callback_,
                         &obj->color_cap_red));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "colorCapGreen", iota_json_object_callback(
                           GoogColorXy_ColorCoordinate_json_encode_callback_,
                           &obj->color_cap_green));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "colorCapBlue", iota_json_object_callback(
                          GoogColorXy_ColorCoordinate_json_encode_callback_,
                          &obj->color_cap_blue));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "colorSetting", iota_json_object_callback(
                          GoogColorXy_ColorCoordinate_json_encode_callback_,
                          &obj->color_setting));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorXy_State object from a tokenized JSON buffer.
 */
IotaStatus GoogColorXy_State_jsmn_decode_(const IotaJsonContext* json_context,
                                          size_t parent_token,
                                          GoogColorXy_State* obj) {
  IotaField config_params_table[] = {
      // TODO(rginda): Decode nested struct color_cap_red as
      // GoogColorXy_ColorCoordinate.

      // TODO(rginda): Decode nested struct color_cap_green as
      // GoogColorXy_ColorCoordinate.

      // TODO(rginda): Decode nested struct color_cap_blue as
      // GoogColorXy_ColorCoordinate.

      // TODO(rginda): Decode nested struct color_setting as
      // GoogColorXy_ColorCoordinate.

  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogColorXy_destroy_(IotaTrait* self) {
  GoogColorXy_destroy((GoogColorXy*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogColorXy_dispatch_(IotaTrait* self,
                                        IotaTraitCommandContext* command,
                                        IotaBuffer* result) {
  return GoogColorXy_dispatch((GoogColorXy*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogColorXy_encode_state_(const IotaTrait* self,
                                      IotaJsonObjectCallbackContext* context) {
  GoogColorXy* trait = (GoogColorXy*)self;
  return GoogColorXy_State_json_encode_callback_(context,
                                                 (void*)(&trait->state));
}

/** IotaTrait vtable for the GoogColorXy trait. */
static const IotaTraitVtable kGoogColorXy_vtable = {
    .destroy = GoogColorXy_destroy_,
    .dispatch = GoogColorXy_dispatch_,
    .encode_state = GoogColorXy_encode_state_,
};

/** GoogColorXy specific create method. */
GoogColorXy* GoogColorXy_create(const char* name, void* user_data) {
  GoogColorXy* self = (GoogColorXy*)IOTA_ALLOC(sizeof(GoogColorXy));
  assert(self != NULL);

  *self = (GoogColorXy){.base = iota_trait_create(
                            &kGoogColorXy_vtable, kGoogColorXy_Id,
                            kGoogColorXy_Name, name,
                            iota_json_raw(kGoogColorXy_JsonSchema), user_data)};

  return self;
}

/** GoogColorXy specific destroy method. */
void GoogColorXy_destroy(GoogColorXy* self) {
  IOTA_FREE(self);
}

/** GoogColorXy specific callback setter. */
void GoogColorXy_set_callbacks(GoogColorXy* self,
                               GoogColorXy_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector for GoogColorXy_ColorCoordinate. */
static bool GoogColorXy_ColorCoordinate_eq_(
    const GoogColorXy_ColorCoordinate* a,
    const GoogColorXy_ColorCoordinate* b) {
  if (a->color_y != b->color_y) {
    return false;
  }
  if (a->color_x != b->color_x) {
    return false;
  }
  return true;
}
/** State change detector. */
static bool state_eq_(const GoogColorXy_State* a, const GoogColorXy_State* b) {
  if (!GoogColorXy_ColorCoordinate_eq_(&a->color_cap_red, &b->color_cap_red)) {
    return false;
  }
  if (!GoogColorXy_ColorCoordinate_eq_(&a->color_cap_green,
                                       &b->color_cap_green)) {
    return false;
  }
  if (!GoogColorXy_ColorCoordinate_eq_(&a->color_cap_blue,
                                       &b->color_cap_blue)) {
    return false;
  }
  if (!GoogColorXy_ColorCoordinate_eq_(&a->color_setting, &b->color_setting)) {
    return false;
  }
  return true;
}

void GoogColorXy_set_state(GoogColorXy* self, const GoogColorXy_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogColorXy_get_state(GoogColorXy* self, GoogColorXy_State* state) {
  *state = self->state;
}

/** GoogColorXy specific dispatch method. */
IotaStatus GoogColorXy_dispatch(GoogColorXy* self,
                                IotaTraitCommandContext* command,
                                IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "colorXy.setConfig") ==
      0) {
    return GoogColorXy_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogColorXy_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"colorSetting\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"colorY\": {\"type\": \"number\", \"maximum\": 1.0, \"minimum\": 0.0, "
    "\"isRequired\": true}, \"colorX\": {\"type\": \"number\", \"maximum\": "
    "1.0, \"minimum\": 0.0, \"isRequired\": true}}}}}}, \"state\": "
    "{\"colorCapRed\": {\"type\": \"object\", \"additionalProperties\": false, "
    "\"properties\": {\"colorY\": {\"type\": \"number\", \"maximum\": 1.0, "
    "\"minimum\": 0.0, \"isRequired\": true}, \"colorX\": {\"type\": "
    "\"number\", \"maximum\": 1.0, \"minimum\": 0.0, \"isRequired\": true}}, "
    "\"isRequired\": true}, \"colorCapGreen\": {\"type\": \"object\", "
    "\"additionalProperties\": false, \"properties\": {\"colorY\": {\"type\": "
    "\"number\", \"maximum\": 1.0, \"minimum\": 0.0, \"isRequired\": true}, "
    "\"colorX\": {\"type\": \"number\", \"maximum\": 1.0, \"minimum\": 0.0, "
    "\"isRequired\": true}}, \"isRequired\": true}, \"colorCapBlue\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"colorY\": {\"type\": \"number\", \"maximum\": 1.0, \"minimum\": 0.0, "
    "\"isRequired\": true}, \"colorX\": {\"type\": \"number\", \"maximum\": "
    "1.0, \"minimum\": 0.0, \"isRequired\": true}}, \"isRequired\": true}, "
    "\"colorSetting\": {\"type\": \"object\", \"additionalProperties\": false, "
    "\"properties\": {\"colorY\": {\"type\": \"number\", \"maximum\": 1.0, "
    "\"minimum\": 0.0, \"isRequired\": true}, \"colorX\": {\"type\": "
    "\"number\", \"maximum\": 1.0, \"minimum\": 0.0, \"isRequired\": true}}, "
    "\"isRequired\": true}}}";
