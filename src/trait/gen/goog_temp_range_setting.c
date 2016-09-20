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
// SOURCE: gwv/goog/traits/temp_range_setting.proto

#include "iota/trait/gen/goog_temp_range_setting.h"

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

/** Root struct for the GoogTempRangeSetting trait. */
struct GoogTempRangeSetting_ {
  IotaTrait base;
  GoogTempRangeSetting_State state;
  GoogTempRangeSetting_Handlers handlers;
};

/** Convert a GoogTempRangeSetting_Errors enum value to a string. */
const char* GoogTempRangeSetting_Errors_value_to_str(
    GoogTempRangeSetting_Errors value) {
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

/** Convert a GoogTempRangeSetting_Errors enum string to a value. */
GoogTempRangeSetting_Errors GoogTempRangeSetting_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogTempRangeSetting_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "valueOutOfRange") == 0) {
    return GoogTempRangeSetting_ERROR_VALUE_OUT_OF_RANGE;
  }
  if (iota_const_buffer_strcmp(buffer, "invalidState") == 0) {
    return GoogTempRangeSetting_ERROR_INVALID_STATE;
  }
  return (GoogTempRangeSetting_Errors)0;
}

/**
 * Decode a GoogTempRangeSetting_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogTempRangeSetting_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempRangeSetting_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_float("lowSetPointC", &obj->low_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("highSetPointC", &obj->high_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** GoogTempRangeSetting specific dispatch method. */
IotaStatus GoogTempRangeSetting_SetConfig_dispatch_(
    GoogTempRangeSetting* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result_buffer) {
  GoogTempRangeSetting_SetConfig_Params params = {};
  GoogTempRangeSetting_SetConfig_Results results = {};
  GoogTempRangeSetting_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogTempRangeSetting_SetConfig_Params_jsmn_decode_(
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
                          GoogTempRangeSetting_Errors_value_to_str(error))),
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

/** Iota JSON Encoder callback for GoogTempRangeSetting_State. */
bool GoogTempRangeSetting_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempRangeSetting_State* obj =
      (const GoogTempRangeSetting_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("lowSetPointC",
                               iota_json_float(obj->low_set_point_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("highSetPointC",
                               iota_json_float(obj->high_set_point_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("minimumLowSetPointC",
                               iota_json_float(obj->minimum_low_set_point_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("maximumLowSetPointC",
                               iota_json_float(obj->maximum_low_set_point_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("minimumHighSetPointC",
                               iota_json_float(obj->minimum_high_set_point_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("maximumHighSetPointC",
                               iota_json_float(obj->maximum_high_set_point_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("minimumDeltaC",
                               iota_json_float(obj->minimum_delta_c));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogTempRangeSetting_State object from a tokenized JSON buffer.
 */
IotaStatus GoogTempRangeSetting_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempRangeSetting_State* obj) {
  IotaField config_params_table[] = {
      iota_field_float("lowSetPointC", &obj->low_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("highSetPointC", &obj->high_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("minimumLowSetPointC", &obj->minimum_low_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("maximumLowSetPointC", &obj->maximum_low_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("minimumHighSetPointC", &obj->minimum_high_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("maximumHighSetPointC", &obj->maximum_high_set_point_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
      iota_field_float("minimumDeltaC", &obj->minimum_delta_c,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogTempRangeSetting_destroy_(IotaTrait* self) {
  GoogTempRangeSetting_destroy((GoogTempRangeSetting*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogTempRangeSetting_dispatch_(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result) {
  return GoogTempRangeSetting_dispatch((GoogTempRangeSetting*)self, command,
                                       result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogTempRangeSetting_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogTempRangeSetting* trait = (GoogTempRangeSetting*)self;
  return GoogTempRangeSetting_State_json_encode_callback_(
      context, (void*)(&trait->state));
}

/** IotaTrait vtable for the GoogTempRangeSetting trait. */
static const IotaTraitVtable kGoogTempRangeSetting_vtable = {
    .destroy = GoogTempRangeSetting_destroy_,
    .dispatch = GoogTempRangeSetting_dispatch_,
    .encode_state = GoogTempRangeSetting_encode_state_,
};

/** GoogTempRangeSetting specific create method. */
GoogTempRangeSetting* GoogTempRangeSetting_create(const char* name,
                                                  void* user_data) {
  GoogTempRangeSetting* self =
      (GoogTempRangeSetting*)IOTA_ALLOC(sizeof(GoogTempRangeSetting));
  assert(self != NULL);

  *self = (GoogTempRangeSetting){
      .base = iota_trait_create(
          &kGoogTempRangeSetting_vtable, kGoogTempRangeSetting_Id,
          kGoogTempRangeSetting_Name, name,
          iota_json_raw(kGoogTempRangeSetting_JsonSchema), user_data)};

  return self;
}

/** GoogTempRangeSetting specific destroy method. */
void GoogTempRangeSetting_destroy(GoogTempRangeSetting* self) {
  IOTA_FREE(self);
}

/** GoogTempRangeSetting specific callback setter. */
void GoogTempRangeSetting_set_callbacks(
    GoogTempRangeSetting* self,
    GoogTempRangeSetting_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogTempRangeSetting_State* a,
                      const GoogTempRangeSetting_State* b) {
  if (a->low_set_point_c != b->low_set_point_c) {
    return false;
  }
  if (a->high_set_point_c != b->high_set_point_c) {
    return false;
  }
  if (a->minimum_low_set_point_c != b->minimum_low_set_point_c) {
    return false;
  }
  if (a->maximum_low_set_point_c != b->maximum_low_set_point_c) {
    return false;
  }
  if (a->minimum_high_set_point_c != b->minimum_high_set_point_c) {
    return false;
  }
  if (a->maximum_high_set_point_c != b->maximum_high_set_point_c) {
    return false;
  }
  if (a->minimum_delta_c != b->minimum_delta_c) {
    return false;
  }
  return true;
}

void GoogTempRangeSetting_set_state(GoogTempRangeSetting* self,
                                    const GoogTempRangeSetting_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogTempRangeSetting_get_state(GoogTempRangeSetting* self,
                                    GoogTempRangeSetting_State* state) {
  *state = self->state;
}

/** GoogTempRangeSetting specific dispatch method. */
IotaStatus GoogTempRangeSetting_dispatch(GoogTempRangeSetting* self,
                                         IotaTraitCommandContext* command,
                                         IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "tempRangeSetting.setConfig") == 0) {
    return GoogTempRangeSetting_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogTempRangeSetting_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"lowSetPointC\": "
    "{\"type\": \"number\"}, \"highSetPointC\": {\"type\": \"number\"}}}}, "
    "\"state\": {\"lowSetPointC\": {\"type\": \"number\", \"isRequired\": "
    "true}, \"highSetPointC\": {\"type\": \"number\", \"isRequired\": true}, "
    "\"minimumLowSetPointC\": {\"type\": \"number\"}, \"maximumLowSetPointC\": "
    "{\"type\": \"number\"}, \"minimumHighSetPointC\": {\"type\": \"number\"}, "
    "\"maximumHighSetPointC\": {\"type\": \"number\"}, \"minimumDeltaC\": "
    "{\"type\": \"number\"}}}";
