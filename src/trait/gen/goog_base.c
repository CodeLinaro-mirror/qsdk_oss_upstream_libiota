// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/vendor/goog/traits/base.proto

#include "iota/trait/gen/goog_base.h"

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

/** Root struct for the GoogBase trait. */
struct GoogBase_ {
  IotaTrait base;
  GoogBase_State state;
  GoogBase_Handlers handlers;
};

/** Convert a GoogBase_Errors enum value to a string. */
const char* GoogBase_Errors_value_to_str(GoogBase_Errors value) {
  switch (value) {
    case 1:
      return "notEnoughBattery";
    default:
      return "unknown";
  }
}

/** Convert a GoogBase_Errors enum string to a value. */
GoogBase_Errors GoogBase_Errors_str_to_value(const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "notEnoughBattery") == 0) {
    return GoogBase_ERROR_NOT_ENOUGH_BATTERY;
  }
  return (GoogBase_Errors)0;
}

/** Convert a GoogBase_MaxRole enum value to a string. */
const char* GoogBase_MaxRole_value_to_str(GoogBase_MaxRole value) {
  switch (value) {
    case 1:
      return "none";
    case 2:
      return "viewer";
    case 3:
      return "user";
    default:
      return "unknown";
  }
}

/** Convert a GoogBase_MaxRole enum string to a value. */
GoogBase_MaxRole GoogBase_MaxRole_str_to_value(const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "none") == 0) {
    return GoogBase_MAX_ROLE_NONE;
  }
  if (iota_const_buffer_strcmp(buffer, "viewer") == 0) {
    return GoogBase_MAX_ROLE_VIEWER;
  }
  if (iota_const_buffer_strcmp(buffer, "user") == 0) {
    return GoogBase_MAX_ROLE_USER;
  }
  return (GoogBase_MaxRole)0;
}

/**
 * Iota JSON Encoder callback for the GoogBase_Network object.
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
 * Decode a GoogBase_Network object from a tokenized JSON buffer.
 */
IotaStatus GoogBase_Network_jsmn_decode_(const IotaJsonContext* json_context,
                                         size_t parent_token,
                                         GoogBase_Network* obj) {
  IotaField config_params_table[] = {
      iota_field_string("name", obj->name, true, sizeof(obj->name)),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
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
IotaStatus GoogBase_UpdateDeviceInfo_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_UpdateDeviceInfo_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_string("location", obj->location, true, sizeof(obj->location)),
      iota_field_string("name", obj->name, true, sizeof(obj->name)),
      iota_field_string("description", obj->description, true,
                        sizeof(obj->description)),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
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
IotaStatus GoogBase_UpdateDeviceInfo_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_UpdateDeviceInfo_Results* obj) {
  // No fields
  return kIotaStatusSuccess;
}

/** GoogBase specific dispatch method. */
IotaStatus GoogBase_UpdateDeviceInfo_dispatch_(GoogBase* self,
                                               IotaTraitCommandContext* command,
                                               IotaBuffer* result_buffer) {
  GoogBase_UpdateDeviceInfo_Params params = {};
  GoogBase_UpdateDeviceInfo_Results results = {};
  GoogBase_Errors errors;
  if (self->handlers.update_device_info) {
    IotaStatus status = GoogBase_UpdateDeviceInfo_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!iota_status_is_success(status)) {
      return status;
    }

    status = self->handlers.update_device_info(
        self, &params, &results, &errors,
        iota_trait_get_user_data((IotaTrait*)self));
    if (!iota_status_is_success(status)) {
      return status;
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s\n", "update_device_info");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  // TODO(rginda) Encode result.
  return kIotaStatusSuccess;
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
IotaStatus GoogBase_Identify_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_Identify_Params* obj) {
  // No fields
  return kIotaStatusSuccess;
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
IotaStatus GoogBase_Identify_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_Identify_Results* obj) {
  // No fields
  return kIotaStatusSuccess;
}

/** GoogBase specific dispatch method. */
IotaStatus GoogBase_Identify_dispatch_(GoogBase* self,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result_buffer) {
  GoogBase_Identify_Params params = {};
  GoogBase_Identify_Results results = {};
  GoogBase_Errors errors;
  if (self->handlers.identify) {
    IotaStatus status = GoogBase_Identify_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!iota_status_is_success(status)) {
      return status;
    }

    status =
        self->handlers.identify(self, &params, &results, &errors,
                                iota_trait_get_user_data((IotaTrait*)self));
    if (!iota_status_is_success(status)) {
      return status;
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s\n", "identify");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  // TODO(rginda) Encode result.
  return kIotaStatusSuccess;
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
IotaStatus GoogBase_UpdateBaseConfiguration_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_UpdateBaseConfiguration_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_boolean("local_pairing_enabled", &obj->local_pairing_enabled,
                         true),
      iota_field_enum("local_anonymous_access_max_role",
                      (int*)(&obj->local_anonymous_access_max_role), true,
                      (EnumParserCallback)GoogBase_MaxRole_str_to_value),
      iota_field_boolean("local_discovery_enabled",
                         &obj->local_discovery_enabled, true),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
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
IotaStatus GoogBase_UpdateBaseConfiguration_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_UpdateBaseConfiguration_Results* obj) {
  // No fields
  return kIotaStatusSuccess;
}

/** GoogBase specific dispatch method. */
IotaStatus GoogBase_UpdateBaseConfiguration_dispatch_(
    GoogBase* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result_buffer) {
  GoogBase_UpdateBaseConfiguration_Params params = {};
  GoogBase_UpdateBaseConfiguration_Results results = {};
  GoogBase_Errors errors;
  if (self->handlers.update_base_configuration) {
    IotaStatus status = GoogBase_UpdateBaseConfiguration_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!iota_status_is_success(status)) {
      return status;
    }

    status = self->handlers.update_base_configuration(
        self, &params, &results, &errors,
        iota_trait_get_user_data((IotaTrait*)self));
    if (!iota_status_is_success(status)) {
      return status;
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s\n", "update_base_configuration");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  // TODO(rginda) Encode result.
  return kIotaStatusSuccess;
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
IotaStatus GoogBase_Reboot_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_Reboot_Params* obj) {
  // No fields
  return kIotaStatusSuccess;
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
IotaStatus GoogBase_Reboot_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBase_Reboot_Results* obj) {
  // No fields
  return kIotaStatusSuccess;
}

/** GoogBase specific dispatch method. */
IotaStatus GoogBase_Reboot_dispatch_(GoogBase* self,
                                     IotaTraitCommandContext* command,
                                     IotaBuffer* result_buffer) {
  GoogBase_Reboot_Params params = {};
  GoogBase_Reboot_Results results = {};
  GoogBase_Errors errors;
  if (self->handlers.reboot) {
    IotaStatus status = GoogBase_Reboot_Params_jsmn_decode_(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!iota_status_is_success(status)) {
      return status;
    }

    status = self->handlers.reboot(self, &params, &results, &errors,
                                   iota_trait_get_user_data((IotaTrait*)self));
    if (!iota_status_is_success(status)) {
      return status;
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s\n", "reboot");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  // TODO(rginda) Encode result.
  return kIotaStatusSuccess;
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
IotaStatus GoogBase_State_jsmn_decode_(const IotaJsonContext* json_context,
                                       size_t parent_token,
                                       GoogBase_State* obj) {
  IotaField config_params_table[] = {
      iota_field_boolean("local_pairing_enabled", &obj->local_pairing_enabled,
                         true),

      iota_field_boolean("local_discovery_enabled",
                         &obj->local_discovery_enabled, true),
      iota_field_string("connection_status", obj->connection_status, true,
                        sizeof(obj->connection_status)),
      iota_field_enum("local_anonymous_access_max_role",
                      (int*)(&obj->local_anonymous_access_max_role), true,
                      (EnumParserCallback)GoogBase_MaxRole_str_to_value),
      iota_field_string("firmware_version", obj->firmware_version, true,
                        sizeof(obj->firmware_version)),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogBase_destroy_(IotaTrait* self) {
  GoogBase_destroy((GoogBase*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogBase_dispatch_(IotaTrait* self,
                                     IotaTraitCommandContext* command,
                                     IotaBuffer* result) {
  return GoogBase_dispatch((GoogBase*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogBase_encode_state_(const IotaTrait* self,
                                   IotaJsonObjectCallbackContext* context) {
  GoogBase* trait = (GoogBase*)self;
  return GoogBase_State_json_encode_callback_(context, (void*)(&trait->state));
}

/** IotaTrait vtable for the GoogBase trait. */
static const IotaTraitVtable kGoogBase_vtable = {
    .destroy = GoogBase_destroy_,
    .dispatch = GoogBase_dispatch_,
    .encode_state = GoogBase_encode_state_,
};

/** GoogBase specific create method. */
GoogBase* GoogBase_create(const char* name, void* user_data) {
  GoogBase* self = (GoogBase*)malloc(sizeof(GoogBase));
  assert(self != NULL);

  *self = (GoogBase){.base = iota_trait_create(
                         &kGoogBase_vtable, name, "base",
                         iota_json_raw(kGoogBase_JsonSchema), user_data)};

  return self;
}

/** GoogBase specific destroy method. */
void GoogBase_destroy(GoogBase* self) {
  free(self);
}

/** GoogBase specific callback setter. */
void GoogBase_set_callbacks(GoogBase* self, GoogBase_Handlers handlers) {
  self->handlers = handlers;
}

void GoogBase_set_state(GoogBase* self, GoogBase_State state) {
  // TODO: Add change detection
  self->state = state;
  iota_trait_notify_state_change(&self->base);
}

/** GoogBase specific dispatch method. */
IotaStatus GoogBase_dispatch(GoogBase* self,
                             IotaTraitCommandContext* command,
                             IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->command_name,
                               "base.updateDeviceInfo") == 0) {
    return GoogBase_UpdateDeviceInfo_dispatch_(self, command, result);
  }
  if (iota_const_buffer_strcmp(&command->command_name, "base.identify") == 0) {
    return GoogBase_Identify_dispatch_(self, command, result);
  }
  if (iota_const_buffer_strcmp(&command->command_name,
                               "base.updateBaseConfiguration") == 0) {
    return GoogBase_UpdateBaseConfiguration_dispatch_(self, command, result);
  }
  if (iota_const_buffer_strcmp(&command->command_name, "base.reboot") == 0) {
    return GoogBase_Reboot_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogBase_JsonSchema[] =
    "{\"commands\": {\"updateDeviceInfo\": {\"minimalRole\": \"manager\", "
    "\"parameters\": {\"description\": {\"type\": \"string\"}, \"location\": "
    "{\"type\": \"string\"}, \"name\": {\"type\": \"string\"}}}, \"identify\": "
    "{}, \"updateBaseConfiguration\": {\"minimalRole\": \"manager\", "
    "\"parameters\": {\"localPairingEnabled\": {\"type\": \"boolean\"}, "
    "\"localAnonymousAccessMaxRole\": {\"type\": \"string\", \"enum\": "
    "[\"none\", \"viewer\", \"user\"]}, \"localDiscoveryEnabled\": {\"type\": "
    "\"boolean\"}}}, \"reboot\": {}}, \"state\": {\"localPairingEnabled\": "
    "{\"type\": \"boolean\", \"isRequired\": true}, \"network\": {\"type\": "
    "\"object\", \"additionalProperties\": false, \"properties\": {\"name\": "
    "{\"type\": \"string\"}}}, \"localDiscoveryEnabled\": {\"type\": "
    "\"boolean\", \"isRequired\": true}, \"connectionStatus\": {\"type\": "
    "\"string\"}, \"localAnonymousAccessMaxRole\": {\"type\": \"string\", "
    "\"enum\": [\"none\", \"viewer\", \"user\"], \"isRequired\": true}, "
    "\"firmwareVersion\": {\"type\": \"string\", \"isRequired\": true}}}";