// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 17:23:40.220940
// SOURCE: gwv/vendor/goog/traits/lock.proto

#include "iota/trait/gen/goog_lock.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the Lock trait. */
struct GoogLock_ {
  IotaTrait base;
  GoogLock_State state;
  GoogLock_Handlers handlers;
};

/** Convert a GoogLock_LockedState enum value to a string. */
const char* GoogLock_LockedState_value_to_str(GoogLock_LockedState value) {
  switch (value) {
    case 0:
      return "LOCKED_STATE_UNKNOWN";
    case 1:
      return "LOCKED_STATE_LOCKED";
    case 2:
      return "LOCKED_STATE_UNLOCKED";
    case 3:
      return "LOCKED_STATE_PARTIALLY_LOCKED";
    default:
      return "GoogLock_UNKNOWN_VALUE";
  }
}

/** Convert a GoogLock_LockedState enum string to a value. */
GoogLock_LockedState GoogLock_LockedState_str_to_value(const char* str) {
  if (strcmp("LOCKED_STATE_UNKNOWN", str) == 0) {
    return GoogLock_LOCKED_STATE_UNKNOWN;
  }
  if (strcmp("LOCKED_STATE_LOCKED", str) == 0) {
    return GoogLock_LOCKED_STATE_LOCKED;
  }
  if (strcmp("LOCKED_STATE_UNLOCKED", str) == 0) {
    return GoogLock_LOCKED_STATE_UNLOCKED;
  }
  if (strcmp("LOCKED_STATE_PARTIALLY_LOCKED", str) == 0) {
    return GoogLock_LOCKED_STATE_PARTIALLY_LOCKED;
  }
  return (GoogLock_LockedState)0;
}

/** Convert a GoogLock_Errors enum value to a string. */
const char* GoogLock_Errors_value_to_str(GoogLock_Errors value) {
  switch (value) {
    case 0:
      return "ERROR_UNKNOWN";
    case 1:
      return "ERROR_JAMMED";
    case 2:
      return "ERROR_LOCKING_NOT_SUPPORTED";
    default:
      return "GoogLock_UNKNOWN_VALUE";
  }
}

/** Convert a GoogLock_Errors enum string to a value. */
GoogLock_Errors GoogLock_Errors_str_to_value(const char* str) {
  if (strcmp("ERROR_UNKNOWN", str) == 0) {
    return GoogLock_ERROR_UNKNOWN;
  }
  if (strcmp("ERROR_JAMMED", str) == 0) {
    return GoogLock_ERROR_JAMMED;
  }
  if (strcmp("ERROR_LOCKING_NOT_SUPPORTED", str) == 0) {
    return GoogLock_ERROR_LOCKING_NOT_SUPPORTED;
  }
  return (GoogLock_Errors)0;
}

/** Iota JSON Encoder callback for GoogLock_SetConfig_Params. */
bool GoogLock_SetConfig_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogLock_SetConfig_Params* obj = (const GoogLock_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "lockedState",
      iota_json_string(GoogLock_LockedState_value_to_str(obj->locked_state)));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogLock_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
bool GoogLock_SetConfig_Params_jsmn_decode_(const IotaConstBuffer json,
                                            const jsmntok_t* tokens,
                                            size_t first_token,
                                            size_t last_token,
                                            GoogLock_SetConfig_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogLock_SetConfig_Results. */
bool GoogLock_SetConfig_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogLock_SetConfig_Results object from a tokenized JSON
 * buffer.
 */
bool GoogLock_SetConfig_Results_jsmn_decode_(const IotaConstBuffer json,
                                             const jsmntok_t* tokens,
                                             size_t first_token,
                                             size_t last_token,
                                             GoogLock_SetConfig_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogLock specific dispatch method. */
void GoogLock_SetConfig_dispatch_(GoogLock* self,
                                  IotaTraitCommandContext* command,
                                  IotaBuffer* result_buffer) {
  GoogLock_SetConfig_Params params = {};
  // TODO(rginda) Parse params.
  GoogLock_SetConfig_Results results = {};
  if (self->handlers.set_config) {
    self->handlers.set_config(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
  }

  // TODO(rginda) Encode result.
}

/** Iota JSON Encoder callback for GoogLock_State. */
bool GoogLock_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogLock_State* obj = (const GoogLock_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "lockedState",
      iota_json_string(GoogLock_LockedState_value_to_str(obj->locked_state)));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("isLockingSupported",
                               iota_json_boolean(obj->is_locking_supported));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogLock_State object from a tokenized JSON buffer.
 */
bool GoogLock_State_jsmn_decode_(const IotaConstBuffer json,
                                 const jsmntok_t* tokens,
                                 size_t first_token,
                                 size_t last_token,
                                 GoogLock_State* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogLock_destroy_(IotaTrait* self) {
  GoogLock_destroy((GoogLock*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static void GoogLock_dispatch_(IotaTrait* self,
                               IotaTraitCommandContext* command,
                               IotaBuffer* result) {
  GoogLock_dispatch((GoogLock*)self, command, result);
}

/** Generic get_state callback for the IotaTrait vtable. */
static bool GoogLock_get_state_(const IotaTrait* self,
                                IotaJsonObjectCallbackContext* context) {
  return GoogLock_State_json_encode_callback_(context, (void*)self);
}

/** IotaTrait vtable for the GoogLock trait. */
static const IotaTraitVtable kGoogLock_vtable = {
    .destroy = GoogLock_destroy_,
    .dispatch = GoogLock_dispatch_,
    .get_state = GoogLock_get_state_,
};

/** GoogLock specific create method. */
GoogLock* GoogLock_create(const char* name) {
  GoogLock* self = (GoogLock*)malloc(sizeof(GoogLock));
  assert(self != NULL);

  *self = (GoogLock){
      .base = iota_trait_create(&kGoogLock_vtable, name, "lock",
                                iota_json_raw(kGoogLock_JsonSchema))};

  return self;
}

/** GoogLock specific destroy method. */
void GoogLock_destroy(GoogLock* self) {
  free(self);
}

/** GoogLock specific dispatch method. */
void GoogLock_dispatch(GoogLock* self,
                       IotaTraitCommandContext* command,
                       IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name, "lock.setConfig") == 0) {
    GoogLock_SetConfig_dispatch_(self, command, result);
  }
}

static const char kGoogLock_JsonSchema[] =
    "{\"vendor_id\": 1, \"trait_id\": 4, \"commands\": {\"setConfig\": "
    "{\"command_id\": 0, \"parameters\": {\"lockedState\": {\"$ref\": "
    "\"#/definitions/LockedState\"}}}}, \"state\": {\"lockedState\": "
    "{\"$ref\": \"#/definitions/LockedState\", \"isRequired\": true}, "
    "\"isLockingSupported\": {\"type\": \"boolean\", \"isRequired\": true}}, "
    "\"definitions\": {\"LockedState\": {\"type\": \"string\", \"enum\": "
    "[\"LOCKED_STATE_UNKNOWN\", \"LOCKED_STATE_LOCKED\", "
    "\"LOCKED_STATE_UNLOCKED\", \"LOCKED_STATE_PARTIALLY_LOCKED\"]}, "
    "\"Errors\": {\"type\": \"string\", \"enum\": [\"ERROR_UNKNOWN\", "
    "\"ERROR_JAMMED\", \"ERROR_LOCKING_NOT_SUPPORTED\"]}}}";