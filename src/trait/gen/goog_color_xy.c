// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 17:23:40.494524
// SOURCE: gwv/vendor/goog/traits/color_xy.proto

#include "iota/trait/gen/goog_color_xy.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the ColorXY trait. */
struct GoogColorXY_ {
  IotaTrait base;
  GoogColorXY_State state;
  GoogColorXY_Handlers handlers;
};

/** Convert a GoogColorXY_Errors enum value to a string. */
const char* GoogColorXY_Errors_value_to_str(GoogColorXY_Errors value) {
  switch (value) {
    case 0:
      return "ERROR_UNKNOWN";
    case 1:
      return "ERROR_COLOR_OUT_OF_RANGE";
    default:
      return "GoogColorXY_UNKNOWN_VALUE";
  }
}

/** Convert a GoogColorXY_Errors enum string to a value. */
GoogColorXY_Errors GoogColorXY_Errors_str_to_value(const char* str) {
  if (strcmp("ERROR_UNKNOWN", str) == 0) {
    return GoogColorXY_ERROR_UNKNOWN;
  }
  if (strcmp("ERROR_COLOR_OUT_OF_RANGE", str) == 0) {
    return GoogColorXY_ERROR_COLOR_OUT_OF_RANGE;
  }
  return (GoogColorXY_Errors)0;
}

/**
 * Iota JSON Encoder callback for the ColorXY ColorCoordinate object.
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
 * Decode a ColorXY ColorCoordinate object from a tokenized JSON
 * buffer.
 */
bool GoogColorXY_ColorCoordinate_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogColorXY_ColorCoordinate* obj) {
  // TODO(rginda): Implement.
  return true;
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
bool GoogColorXY_SetConfig_Params_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogColorXY_SetConfig_Params* obj) {
  // TODO(rginda): Implement.
  return true;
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
bool GoogColorXY_SetConfig_Results_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogColorXY_SetConfig_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogColorXY specific dispatch method. */
void GoogColorXY_SetConfig_dispatch_(GoogColorXY* self,
                                     IotaTraitCommandContext* command,
                                     IotaBuffer* result_buffer) {
  GoogColorXY_SetConfig_Params params = {};
  // TODO(rginda) Parse params.
  GoogColorXY_SetConfig_Results results = {};
  if (self->handlers.set_config) {
    self->handlers.set_config(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
  }

  // TODO(rginda) Encode result.
}

/** Iota JSON Encoder callback for GoogColorXY_State. */
bool GoogColorXY_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXY_State* obj = (const GoogColorXY_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "colorCapGreen", iota_json_object_callback(
                           GoogColorXY_ColorCoordinate_json_encode_callback_,
                           &obj->color_cap_green));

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
  pair = iota_json_object_pair(
      "colorCapBlue", iota_json_object_callback(
                          GoogColorXY_ColorCoordinate_json_encode_callback_,
                          &obj->color_cap_blue));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair(
      "colorCapRed", iota_json_object_callback(
                         GoogColorXY_ColorCoordinate_json_encode_callback_,
                         &obj->color_cap_red));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorXY_State object from a tokenized JSON buffer.
 */
bool GoogColorXY_State_jsmn_decode_(const IotaConstBuffer json,
                                    const jsmntok_t* tokens,
                                    size_t first_token,
                                    size_t last_token,
                                    GoogColorXY_State* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogColorXY_destroy_(IotaTrait* self) {
  GoogColorXY_destroy((GoogColorXY*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static void GoogColorXY_dispatch_(IotaTrait* self,
                                  IotaTraitCommandContext* command,
                                  IotaBuffer* result) {
  GoogColorXY_dispatch((GoogColorXY*)self, command, result);
}

/** Generic get_state callback for the IotaTrait vtable. */
static bool GoogColorXY_get_state_(const IotaTrait* self,
                                   IotaJsonObjectCallbackContext* context) {
  return GoogColorXY_State_json_encode_callback_(context, (void*)self);
}

/** IotaTrait vtable for the GoogColorXY trait. */
static const IotaTraitVtable kGoogColorXY_vtable = {
    .destroy = GoogColorXY_destroy_,
    .dispatch = GoogColorXY_dispatch_,
    .get_state = GoogColorXY_get_state_,
};

/** GoogColorXY specific create method. */
GoogColorXY* GoogColorXY_create(const char* name) {
  GoogColorXY* self = (GoogColorXY*)malloc(sizeof(GoogColorXY));
  assert(self != NULL);

  *self = (GoogColorXY){
      .base = iota_trait_create(&kGoogColorXY_vtable, name, "colorXY",
                                iota_json_raw(kGoogColorXY_JsonSchema))};

  return self;
}

/** GoogColorXY specific destroy method. */
void GoogColorXY_destroy(GoogColorXY* self) {
  free(self);
}

/** GoogColorXY specific dispatch method. */
void GoogColorXY_dispatch(GoogColorXY* self,
                          IotaTraitCommandContext* command,
                          IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name, "colorXY.setConfig") ==
      0) {
    GoogColorXY_SetConfig_dispatch_(self, command, result);
  }
}

static const char kGoogColorXY_JsonSchema[] =
    "{\"vendor_id\": 1, \"trait_id\": 7, \"commands\": {\"setConfig\": "
    "{\"command_id\": 0, \"parameters\": {\"colorSetting\": {\"$ref\": "
    "\"#/definitions/ColorCoordinate\"}}}}, \"state\": {\"colorCapGreen\": "
    "{\"$ref\": \"#/definitions/ColorCoordinate\", \"isRequired\": true}, "
    "\"colorSetting\": {\"$ref\": \"#/definitions/ColorCoordinate\", "
    "\"isRequired\": true}, \"colorCapRed\": {\"$ref\": "
    "\"#/definitions/ColorCoordinate\", \"isRequired\": true}, "
    "\"colorCapBlue\": {\"$ref\": \"#/definitions/ColorCoordinate\", "
    "\"isRequired\": true}}, \"definitions\": {\"Errors\": {\"type\": "
    "\"string\", \"enum\": [\"ERROR_UNKNOWN\", \"ERROR_COLOR_OUT_OF_RANGE\"]}, "
    "\"ColorCoordinate\": {\"type\": \"object\", \"additionalProperties\": "
    "false, \"properties\": {\"colorY\": {\"type\": \"number\", "
    "\"isRequired\": true}, \"colorX\": {\"type\": \"number\", \"isRequired\": "
    "true}}}}}";