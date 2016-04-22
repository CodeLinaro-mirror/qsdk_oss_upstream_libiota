// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 16:19:37.094903
// SOURCE: gwv/vendor/goog/traits/base.proto

#include "iota/trait/gen/goog_base.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the Base trait. */
struct GoogBase_ {
  IotaTrait base;
  GoogBase_State state;
  GoogBase_Handlers handlers;
};

/** Convert a GoogBase_Errors enum value to a string. */
const char* GoogBase_Errors_value_to_str(GoogBase_Errors value) {
  switch (value) {
    case 0:
      return "ERROR_UNKNOWN";
    case 1:
      return "ERROR_NOT_ENOUGH_BATTERY";
    default:
      return "GoogBase_UNKNOWN_VALUE";
  }
}

/** Convert a GoogBase_Errors enum string to a value. */
GoogBase_Errors GoogBase_Errors_str_to_value(const char* str) {
  if (strcmp("ERROR_UNKNOWN", str) == 0) {
    return GoogBase_ERROR_UNKNOWN;
  }
  if (strcmp("ERROR_NOT_ENOUGH_BATTERY", str) == 0) {
    return GoogBase_ERROR_NOT_ENOUGH_BATTERY;
  }
  return (GoogBase_Errors)0;
}

/** Convert a GoogBase_MaxRole enum value to a string. */
const char* GoogBase_MaxRole_value_to_str(GoogBase_MaxRole value) {
  switch (value) {
    case 0:
      return "MAX_ROLE_UNKNOWN";
    case 1:
      return "MAX_ROLE_NONE";
    case 2:
      return "MAX_ROLE_VIEWER";
    case 3:
      return "MAX_ROLE_USER";
    default:
      return "GoogBase_UNKNOWN_VALUE";
  }
}

/** Convert a GoogBase_MaxRole enum string to a value. */
GoogBase_MaxRole GoogBase_MaxRole_str_to_value(const char* str) {
  if (strcmp("MAX_ROLE_UNKNOWN", str) == 0) {
    return GoogBase_MAX_ROLE_UNKNOWN;
  }
  if (strcmp("MAX_ROLE_NONE", str) == 0) {
    return GoogBase_MAX_ROLE_NONE;
  }
  if (strcmp("MAX_ROLE_VIEWER", str) == 0) {
    return GoogBase_MAX_ROLE_VIEWER;
  }
  if (strcmp("MAX_ROLE_USER", str) == 0) {
    return GoogBase_MAX_ROLE_USER;
  }
  return (GoogBase_MaxRole)0;
}

/**
 * Iota JSON Encoder callback for the Base Network object.
 */
bool GoogBase_Network_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogBase_Network* obj = (const GoogBase_Network*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("name", iota_json_string(obj->name));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a Base Network object from a tokenized JSON
 * buffer.
 */
bool GoogBase_Network_jsmn_decode_(const IotaConstBuffer json,
                                   const jsmntok_t* tokens,
                                   size_t first_token,
                                   size_t last_token,
                                   GoogBase_Network* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogBase_UpdateDeviceInfo_Params. */
bool GoogBase_UpdateDeviceInfo_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogBase_UpdateDeviceInfo_Params* obj =
      (const GoogBase_UpdateDeviceInfo_Params*)data;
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
 * Decode a GoogBase_UpdateDeviceInfo_Params object from a tokenized JSON
 * buffer.
 */
bool GoogBase_UpdateDeviceInfo_Params_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogBase_UpdateDeviceInfo_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogBase_UpdateDeviceInfo_Results. */
bool GoogBase_UpdateDeviceInfo_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBase_UpdateDeviceInfo_Results object from a tokenized JSON
 * buffer.
 */
bool GoogBase_UpdateDeviceInfo_Results_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogBase_UpdateDeviceInfo_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogBase specific dispatch method. */
void GoogBase_UpdateDeviceInfo_dispatch_(GoogBase* self,
                                         IotaTraitCommandContext* command,
                                         IotaBuffer* result_buffer) {
  GoogBase_UpdateDeviceInfo_Params params = {};
  // TODO(rginda) Parse params.
  GoogBase_UpdateDeviceInfo_Results results = {};
  if (self->handlers.update_device_info) {
    self->handlers.update_device_info(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "update_device_info");
  }

  // TODO(rginda) Encode result.
}
/** Iota JSON Encoder callback for GoogBase_Identify_Params. */
bool GoogBase_Identify_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBase_Identify_Params object from a tokenized JSON
 * buffer.
 */
bool GoogBase_Identify_Params_jsmn_decode_(const IotaConstBuffer json,
                                           const jsmntok_t* tokens,
                                           size_t first_token,
                                           size_t last_token,
                                           GoogBase_Identify_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogBase_Identify_Results. */
bool GoogBase_Identify_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBase_Identify_Results object from a tokenized JSON
 * buffer.
 */
bool GoogBase_Identify_Results_jsmn_decode_(const IotaConstBuffer json,
                                            const jsmntok_t* tokens,
                                            size_t first_token,
                                            size_t last_token,
                                            GoogBase_Identify_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogBase specific dispatch method. */
void GoogBase_Identify_dispatch_(GoogBase* self,
                                 IotaTraitCommandContext* command,
                                 IotaBuffer* result_buffer) {
  GoogBase_Identify_Params params = {};
  // TODO(rginda) Parse params.
  GoogBase_Identify_Results results = {};
  if (self->handlers.identify) {
    self->handlers.identify(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "identify");
  }

  // TODO(rginda) Encode result.
}
/** Iota JSON Encoder callback for GoogBase_UpdateBaseConfiguration_Params. */
bool GoogBase_UpdateBaseConfiguration_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogBase_UpdateBaseConfiguration_Params* obj =
      (const GoogBase_UpdateBaseConfiguration_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("localPairingEnabled",
                               iota_json_boolean(obj->local_pairing_enabled));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("localAnonymousAccessMaxRole",
                               iota_json_string(GoogBase_MaxRole_value_to_str(
                                   obj->local_anonymous_access_max_role)));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("localDiscoveryEnabled",
                               iota_json_boolean(obj->local_discovery_enabled));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogBase_UpdateBaseConfiguration_Params object from a tokenized JSON
 * buffer.
 */
bool GoogBase_UpdateBaseConfiguration_Params_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogBase_UpdateBaseConfiguration_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogBase_UpdateBaseConfiguration_Results. */
bool GoogBase_UpdateBaseConfiguration_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBase_UpdateBaseConfiguration_Results object from a tokenized
 * JSON
 * buffer.
 */
bool GoogBase_UpdateBaseConfiguration_Results_jsmn_decode_(
    const IotaConstBuffer json,
    const jsmntok_t* tokens,
    size_t first_token,
    size_t last_token,
    GoogBase_UpdateBaseConfiguration_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogBase specific dispatch method. */
void GoogBase_UpdateBaseConfiguration_dispatch_(
    GoogBase* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result_buffer) {
  GoogBase_UpdateBaseConfiguration_Params params = {};
  // TODO(rginda) Parse params.
  GoogBase_UpdateBaseConfiguration_Results results = {};
  if (self->handlers.update_base_configuration) {
    self->handlers.update_base_configuration(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "update_base_configuration");
  }

  // TODO(rginda) Encode result.
}
/** Iota JSON Encoder callback for GoogBase_Reboot_Params. */
bool GoogBase_Reboot_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBase_Reboot_Params object from a tokenized JSON
 * buffer.
 */
bool GoogBase_Reboot_Params_jsmn_decode_(const IotaConstBuffer json,
                                         const jsmntok_t* tokens,
                                         size_t first_token,
                                         size_t last_token,
                                         GoogBase_Reboot_Params* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Iota JSON Encoder callback for GoogBase_Reboot_Results. */
bool GoogBase_Reboot_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBase_Reboot_Results object from a tokenized JSON
 * buffer.
 */
bool GoogBase_Reboot_Results_jsmn_decode_(const IotaConstBuffer json,
                                          const jsmntok_t* tokens,
                                          size_t first_token,
                                          size_t last_token,
                                          GoogBase_Reboot_Results* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** GoogBase specific dispatch method. */
void GoogBase_Reboot_dispatch_(GoogBase* self,
                               IotaTraitCommandContext* command,
                               IotaBuffer* result_buffer) {
  GoogBase_Reboot_Params params = {};
  // TODO(rginda) Parse params.
  GoogBase_Reboot_Results results = {};
  if (self->handlers.reboot) {
    self->handlers.reboot(self, &params, &results);
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "reboot");
  }

  // TODO(rginda) Encode result.
}

/** Iota JSON Encoder callback for GoogBase_State. */
bool GoogBase_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogBase_State* obj = (const GoogBase_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("localPairingEnabled",
                               iota_json_boolean(obj->local_pairing_enabled));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair(
      "network", iota_json_object_callback(
                     GoogBase_Network_json_encode_callback_, &obj->network));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("localDiscoveryEnabled",
                               iota_json_boolean(obj->local_discovery_enabled));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("connectionStatus",
                               iota_json_string(obj->connection_status));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("localAnonymousAccessMaxRole",
                               iota_json_string(GoogBase_MaxRole_value_to_str(
                                   obj->local_anonymous_access_max_role)));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }
  pair = iota_json_object_pair("firmwareVersion",
                               iota_json_string(obj->firmware_version));

  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogBase_State object from a tokenized JSON buffer.
 */
bool GoogBase_State_jsmn_decode_(const IotaConstBuffer json,
                                 const jsmntok_t* tokens,
                                 size_t first_token,
                                 size_t last_token,
                                 GoogBase_State* obj) {
  // TODO(rginda): Implement.
  return true;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogBase_destroy_(IotaTrait* self) {
  GoogBase_destroy((GoogBase*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static void GoogBase_dispatch_(IotaTrait* self,
                               IotaTraitCommandContext* command,
                               IotaBuffer* result) {
  GoogBase_dispatch((GoogBase*)self, command, result);
}

/** Generic get_state callback for the IotaTrait vtable. */
static bool GoogBase_get_state_(const IotaTrait* self,
                                IotaJsonObjectCallbackContext* context) {
  return GoogBase_State_json_encode_callback_(context, (void*)self);
}

/** IotaTrait vtable for the GoogBase trait. */
static const IotaTraitVtable kGoogBase_vtable = {
    .destroy = GoogBase_destroy_,
    .dispatch = GoogBase_dispatch_,
    .get_state = GoogBase_get_state_,
};

/** GoogBase specific create method. */
GoogBase* GoogBase_create(const char* name) {
  GoogBase* self = (GoogBase*)malloc(sizeof(GoogBase));
  assert(self != NULL);

  *self = (GoogBase){
      .base = iota_trait_create(&kGoogBase_vtable, name, "base",
                                iota_json_raw(kGoogBase_JsonSchema))};

  return self;
}

/** GoogBase specific destroy method. */
void GoogBase_destroy(GoogBase* self) {
  free(self);
}

/** GoogBase specific dispatch method. */
void GoogBase_dispatch(GoogBase* self,
                       IotaTraitCommandContext* command,
                       IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name,
                               "base.updateDeviceInfo") == 0) {
    GoogBase_UpdateDeviceInfo_dispatch_(self, command, result);
  }
  if (iota_const_buffer_strcmp(&command->command_name, "base.identify") == 0) {
    GoogBase_Identify_dispatch_(self, command, result);
  }
  if (iota_const_buffer_strcmp(&command->command_name,
                               "base.updateBaseConfiguration") == 0) {
    GoogBase_UpdateBaseConfiguration_dispatch_(self, command, result);
  }
  if (iota_const_buffer_strcmp(&command->command_name, "base.reboot") == 0) {
    GoogBase_Reboot_dispatch_(self, command, result);
  }
}

static const char kGoogBase_JsonSchema[] =
    "{\"vendor_id\": 1, \"trait_id\": 1, \"commands\": {\"updateDeviceInfo\": "
    "{\"command_id\": 0, \"minimalRole\": \"manager\", \"parameters\": "
    "{\"description\": {\"type\": \"string\"}, \"location\": {\"type\": "
    "\"string\"}, \"name\": {\"type\": \"string\"}}}, \"identify\": "
    "{\"command_id\": 1}, \"updateBaseConfiguration\": {\"command_id\": 2, "
    "\"minimalRole\": \"manager\", \"parameters\": {\"localPairingEnabled\": "
    "{\"type\": \"boolean\"}, \"localAnonymousAccessMaxRole\": {\"$ref\": "
    "\"#/definitions/MaxRole\"}, \"localDiscoveryEnabled\": {\"type\": "
    "\"boolean\"}}}, \"reboot\": {\"command_id\": 3}}, \"state\": "
    "{\"localPairingEnabled\": {\"type\": \"boolean\", \"isRequired\": true}, "
    "\"network\": {\"$ref\": \"#/definitions/Network\"}, "
    "\"localDiscoveryEnabled\": {\"type\": \"boolean\", \"isRequired\": true}, "
    "\"connectionStatus\": {\"type\": \"string\"}, "
    "\"localAnonymousAccessMaxRole\": {\"$ref\": \"#/definitions/MaxRole\", "
    "\"isRequired\": true}, \"firmwareVersion\": {\"type\": \"string\", "
    "\"isRequired\": true}}, \"definitions\": {\"Errors\": {\"type\": "
    "\"string\", \"enum\": [\"ERROR_UNKNOWN\", \"ERROR_NOT_ENOUGH_BATTERY\"]}, "
    "\"MaxRole\": {\"type\": \"string\", \"enum\": [\"MAX_ROLE_UNKNOWN\", "
    "\"MAX_ROLE_NONE\", \"MAX_ROLE_VIEWER\", \"MAX_ROLE_USER\"]}, \"Network\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"name\": {\"type\": \"string\"}}}}}";