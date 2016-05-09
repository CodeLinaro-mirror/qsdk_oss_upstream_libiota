// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/vendor/goog/traits/privet.proto

#include "iota/trait/gen/goog_privet.h"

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

/** Root struct for the GoogPrivet trait. */
struct GoogPrivet_ {
  IotaTrait base;
  GoogPrivet_State state;
  GoogPrivet_Handlers handlers;
};

/** Convert a GoogPrivet_Errors enum value to a string. */
const char* GoogPrivet_Errors_value_to_str(GoogPrivet_Errors value) {
  switch (value) {
    default:
      return "unknown";
  }
}

/** Convert a GoogPrivet_Errors enum string to a value. */
GoogPrivet_Errors GoogPrivet_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  return (GoogPrivet_Errors)0;
}

/** Convert a GoogPrivet_MaxRole enum value to a string. */
const char* GoogPrivet_MaxRole_value_to_str(GoogPrivet_MaxRole value) {
  switch (value) {
    case 1:
      return "none";
    case 2:
      return "viewer";
    case 3:
      return "user";
    case 4:
      return "manager";
    default:
      return "unknown";
  }
}

/** Convert a GoogPrivet_MaxRole enum string to a value. */
GoogPrivet_MaxRole GoogPrivet_MaxRole_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "none") == 0) {
    return GoogPrivet_MAX_ROLE_NONE;
  }
  if (iota_const_buffer_strcmp(buffer, "viewer") == 0) {
    return GoogPrivet_MAX_ROLE_VIEWER;
  }
  if (iota_const_buffer_strcmp(buffer, "user") == 0) {
    return GoogPrivet_MAX_ROLE_USER;
  }
  if (iota_const_buffer_strcmp(buffer, "manager") == 0) {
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
IotaStatus GoogPrivet_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogPrivet_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("max_role_for_anonymous_access",
                      (int*)(&obj->max_role_for_anonymous_access), true,
                      (EnumParserCallback)GoogPrivet_MaxRole_str_to_value),
      iota_field_boolean("is_local_access_enabled",
                         &obj->is_local_access_enabled, true),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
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
IotaStatus GoogPrivet_SetConfig_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogPrivet_SetConfig_Results* obj) {
  // No fields
  return kIotaStatusSuccess;
}

/** GoogPrivet specific dispatch method. */
IotaStatus GoogPrivet_SetConfig_dispatch_(GoogPrivet* self,
                                          IotaTraitCommandContext* command,
                                          IotaBuffer* result_buffer) {
  GoogPrivet_SetConfig_Params params = {};
  GoogPrivet_SetConfig_Results results = {};
  GoogPrivet_Errors errors;
  if (self->handlers.set_config) {
    IotaStatus status = GoogPrivet_SetConfig_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!iota_status_is_success(status)) {
      return status;
    }

    status =
        self->handlers.set_config(self, &params, &results, &errors,
                                  iota_trait_get_user_data((IotaTrait*)self));
    if (!iota_status_is_success(status)) {
      return status;
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s\n", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  // TODO(rginda) Encode result.
  return kIotaStatusSuccess;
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
IotaStatus GoogPrivet_State_jsmn_decode_(const IotaJsonContext* json_context,
                                         size_t parent_token,
                                         GoogPrivet_State* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("max_role_for_anonymous_access",
                      (int*)(&obj->max_role_for_anonymous_access), true,
                      (EnumParserCallback)GoogPrivet_MaxRole_str_to_value),
      iota_field_boolean("is_local_access_enabled",
                         &obj->is_local_access_enabled, true),
      iota_field_string("api_version", obj->api_version, true,
                        sizeof(obj->api_version)),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogPrivet_destroy_(IotaTrait* self) {
  GoogPrivet_destroy((GoogPrivet*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogPrivet_dispatch_(IotaTrait* self,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result) {
  return GoogPrivet_dispatch((GoogPrivet*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogPrivet_encode_state_(const IotaTrait* self,
                                     IotaJsonObjectCallbackContext* context) {
  GoogPrivet* trait = (GoogPrivet*)self;
  return GoogPrivet_State_json_encode_callback_(context,
                                                (void*)(&trait->state));
}

/** IotaTrait vtable for the GoogPrivet trait. */
static const IotaTraitVtable kGoogPrivet_vtable = {
    .destroy = GoogPrivet_destroy_,
    .dispatch = GoogPrivet_dispatch_,
    .encode_state = GoogPrivet_encode_state_,
};

/** GoogPrivet specific create method. */
GoogPrivet* GoogPrivet_create(const char* name, void* user_data) {
  GoogPrivet* self = (GoogPrivet*)malloc(sizeof(GoogPrivet));
  assert(self != NULL);

  *self = (GoogPrivet){.base = iota_trait_create(
                           &kGoogPrivet_vtable, name, "privet",
                           iota_json_raw(kGoogPrivet_JsonSchema), user_data)};

  return self;
}

/** GoogPrivet specific destroy method. */
void GoogPrivet_destroy(GoogPrivet* self) {
  free(self);
}

/** GoogPrivet specific callback setter. */
void GoogPrivet_set_callbacks(GoogPrivet* self, GoogPrivet_Handlers handlers) {
  self->handlers = handlers;
}

void GoogPrivet_set_state(GoogPrivet* self, GoogPrivet_State state) {
  // TODO: Add change detection
  self->state = state;
  iota_trait_notify_state_change(&self->base);
}

/** GoogPrivet specific dispatch method. */
IotaStatus GoogPrivet_dispatch(GoogPrivet* self,
                               IotaTraitCommandContext* command,
                               IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name, "privet.setConfig") ==
      0) {
    return GoogPrivet_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogPrivet_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"minimalRole\": \"manager\", "
    "\"parameters\": {\"maxRoleForAnonymousAccess\": {\"type\": \"string\", "
    "\"enum\": [\"none\", \"viewer\", \"user\", \"manager\"]}, "
    "\"isLocalAccessEnabled\": {\"type\": \"boolean\"}}}}, \"state\": "
    "{\"maxRoleForAnonymousAccess\": {\"type\": \"string\", \"enum\": "
    "[\"none\", \"viewer\", \"user\", \"manager\"], \"isRequired\": true}, "
    "\"isLocalAccessEnabled\": {\"type\": \"boolean\", \"isRequired\": true}, "
    "\"apiVersion\": {\"type\": \"string\", \"isRequired\": true}}}";