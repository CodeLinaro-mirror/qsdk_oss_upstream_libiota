// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/color_xy.proto

#include "iota/trait/gen/goog_color_xy.h"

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

/** Root struct for the GoogColorXY trait. */
struct GoogColorXY_ {
  IotaTrait base;
  GoogColorXY_State state;
  GoogColorXY_Handlers handlers;
  GoogColorXY_Subtraits subtraits;
};

/** Convert a GoogColorXY_Errors enum value to a string. */
const char* GoogColorXY_Errors_value_to_str(GoogColorXY_Errors value) {
  switch (value) {
    case 1:
      return "colorOutOfRange";
    default:
      return "unknown";
  }
}

/** Convert a GoogColorXY_Errors enum string to a value. */
GoogColorXY_Errors GoogColorXY_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "colorOutOfRange") == 0) {
    return GoogColorXY_ERROR_COLOR_OUT_OF_RANGE;
  }
  return (GoogColorXY_Errors)0;
}

/**
 * Iota JSON Encoder callback for the GoogColorXY_ColorCoordinate object.
 */
bool GoogColorXY_ColorCoordinate_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXY_ColorCoordinate* obj =
      (const GoogColorXY_ColorCoordinate*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("colorY", iota_json_float(obj->colorY));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("colorX", iota_json_float(obj->colorX));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorXY_ColorCoordinate object from a tokenized JSON buffer.
 */
IotaStatus GoogColorXY_ColorCoordinate_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogColorXY_ColorCoordinate* obj) {
  IotaField config_params_table[] = {
      iota_field_float("colorY", &obj->colorY, kIotaFieldRequired, 0, 1),
      iota_field_float("colorX", &obj->colorX, kIotaFieldRequired, 0, 1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Iota JSON Encoder callback for GoogColorXY_SetConfig_Params. */
bool GoogColorXY_SetConfig_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXY_SetConfig_Params* obj =
      (const GoogColorXY_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "colorSetting", iota_json_object_callback(
                          GoogColorXY_ColorCoordinate_json_encode_callback_,
                          &obj->color_setting));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorXY_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogColorXY_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogColorXY_SetConfig_Params* obj) {
  IotaField config_params_table[] = {

  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Iota JSON Encoder callback for GoogColorXY_SetConfig_Results. */
bool GoogColorXY_SetConfig_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogColorXY_SetConfig_Results object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogColorXY_SetConfig_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogColorXY_SetConfig_Results* obj) {
  // No fields.
  return kIotaStatusSuccess;
}

/** GoogColorXY specific dispatch method. */
IotaStatus GoogColorXY_SetConfig_dispatch_(GoogColorXY* self,
                                           IotaTraitCommandContext* command,
                                           IotaBuffer* result_buffer) {
  GoogColorXY_SetConfig_Params params = {};
  GoogColorXY_SetConfig_Results results = {};
  GoogColorXY_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogColorXY_SetConfig_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!iota_status_is_success(status)) {
      return status;
    }

    IotaTraitCallbackStatus callback_status =
        self->handlers.set_config(self, &params, &results, &error,
                                  iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status != kIotaTraitCallbackStatusSuccess) {
      IotaJsonObjectPair values[] = {
          iota_json_object_pair(
              "code", iota_json_string(GoogColorXY_Errors_value_to_str(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        return kIotaStatusTraitErrorEncodingFailure;
      }
      return kIotaStatusTraitCallbackFailure;
    } else {
      // TODO(rginda) Encode result.
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s\n", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  return kIotaStatusSuccess;
}

/** Iota JSON Encoder callback for GoogColorXY_State. */
bool GoogColorXY_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXY_State* obj = (const GoogColorXY_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "colorCapRed", iota_json_object_callback(
                         GoogColorXY_ColorCoordinate_json_encode_callback_,
                         &obj->color_cap_red));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "colorCapGreen", iota_json_object_callback(
                           GoogColorXY_ColorCoordinate_json_encode_callback_,
                           &obj->color_cap_green));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "colorCapBlue", iota_json_object_callback(
                          GoogColorXY_ColorCoordinate_json_encode_callback_,
                          &obj->color_cap_blue));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "colorSetting", iota_json_object_callback(
                          GoogColorXY_ColorCoordinate_json_encode_callback_,
                          &obj->color_setting));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorXY_State object from a tokenized JSON buffer.
 */
IotaStatus GoogColorXY_State_jsmn_decode_(const IotaJsonContext* json_context,
                                          size_t parent_token,
                                          GoogColorXY_State* obj) {
  IotaField config_params_table[] = {

  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogColorXY_destroy_(IotaTrait* self) {
  GoogColorXY_destroy((GoogColorXY*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogColorXY_dispatch_(IotaTrait* self,
                                        IotaTraitCommandContext* command,
                                        IotaBuffer* result) {
  return GoogColorXY_dispatch((GoogColorXY*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogColorXY_encode_state_(const IotaTrait* self,
                                      IotaJsonObjectCallbackContext* context) {
  GoogColorXY* trait = (GoogColorXY*)self;
  return GoogColorXY_State_json_encode_callback_(context,
                                                 (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogColorXY_get_subtrait_(const IotaTrait* self,
                                            size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogColorXY trait. */
static const IotaTraitVtable kGoogColorXY_vtable = {
    .destroy = GoogColorXY_destroy_,
    .dispatch = GoogColorXY_dispatch_,
    .get_subtrait = GoogColorXY_get_subtrait_,
    .encode_state = GoogColorXY_encode_state_,
};

/** GoogColorXY specific create method. */
GoogColorXY* GoogColorXY_create(const char* name, void* user_data) {
  GoogColorXY* self = (GoogColorXY*)IOTA_ALLOC(sizeof(GoogColorXY));
  assert(self != NULL);

  *self = (GoogColorXY){.base = iota_trait_create(
                            &kGoogColorXY_vtable, name, "colorXY",
                            iota_json_raw(kGoogColorXY_JsonSchema), user_data)};

  return self;
}

/** GoogColorXY specific destroy method. */
void GoogColorXY_destroy(GoogColorXY* self) {
  IOTA_FREE(self);
}

/** GoogColorXY specific callback setter. */
void GoogColorXY_set_callbacks(GoogColorXY* self,
                               GoogColorXY_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector for GoogColorXY_ColorCoordinate. */
static bool GoogColorXY_ColorCoordinate_eq_(
    const GoogColorXY_ColorCoordinate* a,
    const GoogColorXY_ColorCoordinate* b) {
  if (a->colorY != b->colorY) {
    return false;
  }
  if (a->colorX != b->colorX) {
    return false;
  }
  return true;
}
/** State change detector. */
static bool state_eq_(const GoogColorXY_State* a, const GoogColorXY_State* b) {
  if (!GoogColorXY_ColorCoordinate_eq_(&a->color_cap_red, &b->color_cap_red)) {
    return false;
  }
  if (!GoogColorXY_ColorCoordinate_eq_(&a->color_cap_green,
                                       &b->color_cap_green)) {
    return false;
  }
  if (!GoogColorXY_ColorCoordinate_eq_(&a->color_cap_blue,
                                       &b->color_cap_blue)) {
    return false;
  }
  if (!GoogColorXY_ColorCoordinate_eq_(&a->color_setting, &b->color_setting)) {
    return false;
  }
  return true;
}

void GoogColorXY_set_state(GoogColorXY* self, GoogColorXY_State state) {
  if (!state_eq_(&self->state, &state)) {
    self->state = state;
    iota_trait_notify_state_change(&self->base);
  }
}

/** GoogColorXY specific dispatch method. */
IotaStatus GoogColorXY_dispatch(GoogColorXY* self,
                                IotaTraitCommandContext* command,
                                IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "colorXY.setConfig") ==
      0) {
    return GoogColorXY_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogColorXY_JsonSchema[] =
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