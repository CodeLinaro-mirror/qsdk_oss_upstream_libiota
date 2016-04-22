// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 16:19:37.356561
// SOURCE: gwv/vendor/goog/traits/privet.proto

#include "iota/trait/gen/goog_privet.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the Privet trait. */
struct GoogPrivet_ {
  IotaTrait base;
  GoogPrivet_State state;
  GoogPrivet_Handlers handlers;
};

/** Convert a GoogPrivet_Errors enum value to a string. */
const char* GoogPrivet_Errors_value_to_str(GoogPrivet_Errors value) {
  switch (value) {
    case 0:
      return "ERROR_UNKNOWN";
    default:
      return "GoogPrivet_UNKNOWN_VALUE";
  }
}

/** Convert a GoogPrivet_Errors enum string to a value. */
GoogPrivet_Errors GoogPrivet_Errors_str_to_value(const char* str) {
  if (strcmp("ERROR_UNKNOWN", str) == 0) {
    return GoogPrivet_ERROR_UNKNOWN;
  }
  return (GoogPrivet_Errors)0;
}

/** Convert a GoogPrivet_MaxRole enum value to a string. */
const char* GoogPrivet_MaxRole_value_to_str(GoogPrivet_MaxRole value) {
  switch (value) {
    case 0:
      return "MAX_ROLE_UNKNOWN";
    case 1:
      return "MAX_ROLE_NONE";
    case 2:
      return "MAX_ROLE_VIEWER";
    case 3:
      return "MAX_ROLE_USER";
    case 4:
      return "MAX_ROLE_MANAGER";
    default:
      return "GoogPrivet_UNKNOWN_VALUE";
  }
}

/** Convert a GoogPrivet_MaxRole enum string to a value. */
GoogPrivet_MaxRole GoogPrivet_MaxRole_str_to_value(const char* str) {
  if (strcmp("MAX_ROLE_UNKNOWN", str) == 0) {
    return GoogPrivet_MAX_ROLE_UNKNOWN;
  }
  if (strcmp("MAX_ROLE_NONE", str) == 0) {
    return GoogPrivet_MAX_ROLE_NONE;
  }
  if (strcmp("MAX_ROLE_VIEWER", str) == 0) {
    return GoogPrivet_MAX_ROLE_VIEWER;
  }
  if (strcmp("MAX_ROLE_USER", str) == 0) {
    return GoogPrivet_MAX_ROLE_USER;
  }
  if (strcmp("MAX_ROLE_MANAGER", str) == 0) {
    return GoogPrivet_MAX_ROLE_MANAGER;
  }
  return (GoogPrivet_MaxRole)0;
}

/** Iota JSON Encoder callback for GoogPrivet_SetConfig_Params. */
bool GoogPrivet_SetConfig_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogPrivet_SetConfig_Params* obj =
      (const GoogPrivet_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("maxRoleForAnonymousAccess",
                               iota_json_string(GoogPrivet_MaxRole_value_to_str(
                                   obj->max_role_for_anonymous_access)));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("isLocalAccessEnabled",
                               iota_json_boolean(obj->is_local_access_enabled));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogPrivet_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
bool GoogPrivet_SetConfig_Params_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogPrivet_SetConfig_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogPrivet_SetConfig_Results. */
bool GoogPrivet_SetConfig_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogPrivet_SetConfig_Results object from a tokenized JSON
 * buffer.
 */
bool GoogPrivet_SetConfig_Results_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogPrivet_SetConfig_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogPrivet specific dispatch method. */
void GoogPrivet_SetConfig_dispatch_(GoogPrivet* self,
                                    IotaTraitCommandContext* command,
                                    IotaBuffer* result_buffer) {
  GoogPrivet_SetConfig_Params params = {};
  // TODO(rginda) Parse params.
  GoogPrivet_SetConfig_Results results = {};
  if (self->handlers.set_config) {
    self->handlers.set_config(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
  }

  // TODO(rginda) Encode result.
}

/** Iota JSON Encoder callback for GoogPrivet_State. */
bool GoogPrivet_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogPrivet_State* obj = (const GoogPrivet_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("maxRoleForAnonymousAccess",
                               iota_json_string(GoogPrivet_MaxRole_value_to_str(
                                   obj->max_role_for_anonymous_access)));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("isLocalAccessEnabled",
                               iota_json_boolean(obj->is_local_access_enabled));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair =
      iota_json_object_pair("apiVersion", iota_json_string(obj->api_version));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogPrivet_State object from a tokenized JSON buffer.
 */
bool GoogPrivet_State_jsmn_decode_(const IotaConstBuffer json,
                                   const jsmntok_t* tokens,
                                   size_t first_token,
                                   size_t last_token,
                                   GoogPrivet_State* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogPrivet_destroy_(IotaTrait* self) {
  GoogPrivet_destroy((GoogPrivet*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static void GoogPrivet_dispatch_(IotaTrait* self,
                                 IotaTraitCommandContext* command,
                                 IotaBuffer* result) {
  GoogPrivet_dispatch((GoogPrivet*)self, command, result);
}

/** Generic get_state callback for the IotaTrait vtable. */
static bool GoogPrivet_get_state_(const IotaTrait* self,
                                  IotaJsonObjectCallbackContext* context) {
  return GoogPrivet_State_json_encode_callback_(context, (void*)self);
}

/** IotaTrait vtable for the GoogPrivet trait. */
static const IotaTraitVtable kGoogPrivet_vtable = {
    .destroy = GoogPrivet_destroy_,
    .dispatch = GoogPrivet_dispatch_,
    .get_state = GoogPrivet_get_state_,
};

/** GoogPrivet specific create method. */
GoogPrivet* GoogPrivet_create(const char* name) {
  GoogPrivet* self = (GoogPrivet*)malloc(sizeof(GoogPrivet));
  assert(self != NULL);

  *self = (GoogPrivet){
      .base = iota_trait_create(&kGoogPrivet_vtable, name, "privet",
                                iota_json_raw(kGoogPrivet_JsonSchema))};

  return self;
}

/** GoogPrivet specific destroy method. */
void GoogPrivet_destroy(GoogPrivet* self) {
  free(self);
}

/** GoogPrivet specific dispatch method. */
void GoogPrivet_dispatch(GoogPrivet* self,
                         IotaTraitCommandContext* command,
                         IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name, "privet.setConfig") ==
      0) {
    GoogPrivet_SetConfig_dispatch_(self, command, result);
  }
}

static const char kGoogPrivet_JsonSchema[] =
    "{\"vendor_id\": 1, \"trait_id\": 3, \"commands\": {\"setConfig\": "
    "{\"command_id\": 0, \"minimalRole\": \"manager\", \"parameters\": "
    "{\"maxRoleForAnonymousAccess\": {\"$ref\": \"#/definitions/MaxRole\"}, "
    "\"isLocalAccessEnabled\": {\"type\": \"boolean\"}}}}, \"state\": "
    "{\"maxRoleForAnonymousAccess\": {\"$ref\": \"#/definitions/MaxRole\", "
    "\"isRequired\": true}, \"isLocalAccessEnabled\": {\"type\": \"boolean\", "
    "\"isRequired\": true}, \"apiVersion\": {\"type\": \"string\", "
    "\"isRequired\": true}}, \"definitions\": {\"Errors\": {\"type\": "
    "\"string\", \"enum\": [\"ERROR_UNKNOWN\"]}, \"MaxRole\": {\"type\": "
    "\"string\", \"enum\": [\"MAX_ROLE_UNKNOWN\", \"MAX_ROLE_NONE\", "
    "\"MAX_ROLE_VIEWER\", \"MAX_ROLE_USER\", \"MAX_ROLE_MANAGER\"]}}}";