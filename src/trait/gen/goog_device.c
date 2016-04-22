// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 16:19:37.261071
// SOURCE: gwv/vendor/goog/traits/device.proto

#include "iota/trait/gen/goog_device.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the Device trait. */
struct GoogDevice_ {
  IotaTrait base;
  GoogDevice_State state;
  GoogDevice_Handlers handlers;
};

/** Convert a GoogDevice_Errors enum value to a string. */
const char* GoogDevice_Errors_value_to_str(GoogDevice_Errors value) {
  switch (value) {
    case 0:
      return "ERROR_UNKNOWN";
    default:
      return "GoogDevice_UNKNOWN_VALUE";
  }
}

/** Convert a GoogDevice_Errors enum string to a value. */
GoogDevice_Errors GoogDevice_Errors_str_to_value(const char* str) {
  if (strcmp("ERROR_UNKNOWN", str) == 0) {
    return GoogDevice_ERROR_UNKNOWN;
  }
  return (GoogDevice_Errors)0;
}

/** Iota JSON Encoder callback for GoogDevice_SetConfig_Params. */
bool GoogDevice_SetConfig_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogDevice_SetConfig_Params* obj =
      (const GoogDevice_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("location", iota_json_string(obj->location));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("name", iota_json_string(obj->name));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair =
      iota_json_object_pair("description", iota_json_string(obj->description));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogDevice_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
bool GoogDevice_SetConfig_Params_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogDevice_SetConfig_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogDevice_SetConfig_Results. */
bool GoogDevice_SetConfig_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogDevice_SetConfig_Results object from a tokenized JSON
 * buffer.
 */
bool GoogDevice_SetConfig_Results_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogDevice_SetConfig_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogDevice specific dispatch method. */
void GoogDevice_SetConfig_dispatch_(GoogDevice* self,
                                    IotaTraitCommandContext* command,
                                    IotaBuffer* result_buffer) {
  GoogDevice_SetConfig_Params params = {};
  // TODO(rginda) Parse params.
  GoogDevice_SetConfig_Results results = {};
  if (self->handlers.set_config) {
    self->handlers.set_config(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
  }

  // TODO(rginda) Encode result.
}

/** Iota JSON Encoder callback for GoogDevice_State. */
bool GoogDevice_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogDevice_State* obj = (const GoogDevice_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("name", iota_json_string(obj->name));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("serialNumber",
                               iota_json_string(obj->serial_number));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair =
      iota_json_object_pair("hardwareId", iota_json_string(obj->hardware_id));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("location", iota_json_string(obj->location));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("firmwareVersion",
                               iota_json_string(obj->firmware_version));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair =
      iota_json_object_pair("description", iota_json_string(obj->description));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogDevice_State object from a tokenized JSON buffer.
 */
bool GoogDevice_State_jsmn_decode_(const IotaConstBuffer json,
                                   const jsmntok_t* tokens,
                                   size_t first_token,
                                   size_t last_token,
                                   GoogDevice_State* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogDevice_destroy_(IotaTrait* self) {
  GoogDevice_destroy((GoogDevice*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static void GoogDevice_dispatch_(IotaTrait* self,
                                 IotaTraitCommandContext* command,
                                 IotaBuffer* result) {
  GoogDevice_dispatch((GoogDevice*)self, command, result);
}

/** Generic get_state callback for the IotaTrait vtable. */
static bool GoogDevice_get_state_(const IotaTrait* self,
                                  IotaJsonObjectCallbackContext* context) {
  return GoogDevice_State_json_encode_callback_(context, (void*)self);
}

/** IotaTrait vtable for the GoogDevice trait. */
static const IotaTraitVtable kGoogDevice_vtable = {
    .destroy = GoogDevice_destroy_,
    .dispatch = GoogDevice_dispatch_,
    .get_state = GoogDevice_get_state_,
};

/** GoogDevice specific create method. */
GoogDevice* GoogDevice_create(const char* name) {
  GoogDevice* self = (GoogDevice*)malloc(sizeof(GoogDevice));
  assert(self != NULL);

  *self = (GoogDevice){
      .base = iota_trait_create(&kGoogDevice_vtable, name, "device",
                                iota_json_raw(kGoogDevice_JsonSchema))};

  return self;
}

/** GoogDevice specific destroy method. */
void GoogDevice_destroy(GoogDevice* self) {
  free(self);
}

/** GoogDevice specific dispatch method. */
void GoogDevice_dispatch(GoogDevice* self,
                         IotaTraitCommandContext* command,
                         IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name, "device.setConfig") ==
      0) {
    GoogDevice_SetConfig_dispatch_(self, command, result);
  }
}

static const char kGoogDevice_JsonSchema[] =
    "{\"vendor_id\": 1, \"trait_id\": 2, \"commands\": {\"setConfig\": "
    "{\"command_id\": 0, \"parameters\": {\"description\": {\"type\": "
    "\"string\"}, \"location\": {\"type\": \"string\"}, \"name\": {\"type\": "
    "\"string\"}}}}, \"state\": {\"description\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"serialNumber\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"hardwareId\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"location\": {\"type\": \"string\"}, "
    "\"firmwareVersion\": {\"type\": \"string\", \"isRequired\": true}, "
    "\"name\": {\"type\": \"string\", \"isRequired\": true}}, \"definitions\": "
    "{\"Errors\": {\"type\": \"string\", \"enum\": [\"ERROR_UNKNOWN\"]}}}";