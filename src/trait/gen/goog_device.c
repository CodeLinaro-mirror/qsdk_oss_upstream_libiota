// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/device.proto

#include "iota/trait/gen/goog_device.h"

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

/** Root struct for the GoogDevice trait. */
struct GoogDevice_ {
  IotaTrait base;
  GoogDevice_State state;
  GoogDevice_Handlers handlers;
  GoogDevice_Subtraits subtraits;
};

/** Convert a GoogDevice_Errors enum value to a string. */
const char* GoogDevice_Errors_value_to_str(GoogDevice_Errors value) {
  switch (value) {
    default:
      return "unknown";
  }
}

/** Convert a GoogDevice_Errors enum string to a value. */
GoogDevice_Errors GoogDevice_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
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
IotaStatus GoogDevice_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogDevice_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_string("location", obj->location, kIotaFieldRequired,
                        sizeof(obj->location)),
      iota_field_string("name", obj->name, kIotaFieldRequired,
                        sizeof(obj->name)),
      iota_field_string("description", obj->description, kIotaFieldRequired,
                        sizeof(obj->description)),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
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
IotaStatus GoogDevice_SetConfig_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogDevice_SetConfig_Results* obj) {
  // No fields.
  return kIotaStatusSuccess;
}

/** GoogDevice specific dispatch method. */
IotaStatus GoogDevice_SetConfig_dispatch_(GoogDevice* self,
                                          IotaTraitCommandContext* command,
                                          IotaBuffer* result_buffer) {
  GoogDevice_SetConfig_Params params = {};
  GoogDevice_SetConfig_Results results = {};
  GoogDevice_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogDevice_SetConfig_Params_jsmn_decode_(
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
              "code", iota_json_string(GoogDevice_Errors_value_to_str(error))),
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
IotaStatus GoogDevice_State_jsmn_decode_(const IotaJsonContext* json_context,
                                         size_t parent_token,
                                         GoogDevice_State* obj) {
  IotaField config_params_table[] = {
      iota_field_string("name", obj->name, kIotaFieldRequired,
                        sizeof(obj->name)),
      iota_field_string("serial_number", obj->serial_number, kIotaFieldRequired,
                        sizeof(obj->serial_number)),
      iota_field_string("hardware_id", obj->hardware_id, kIotaFieldRequired,
                        sizeof(obj->hardware_id)),
      iota_field_string("location", obj->location, kIotaFieldRequired,
                        sizeof(obj->location)),
      iota_field_string("firmware_version", obj->firmware_version,
                        kIotaFieldRequired, sizeof(obj->firmware_version)),
      iota_field_string("description", obj->description, kIotaFieldRequired,
                        sizeof(obj->description)),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogDevice_destroy_(IotaTrait* self) {
  GoogDevice_destroy((GoogDevice*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogDevice_dispatch_(IotaTrait* self,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result) {
  return GoogDevice_dispatch((GoogDevice*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogDevice_encode_state_(const IotaTrait* self,
                                     IotaJsonObjectCallbackContext* context) {
  GoogDevice* trait = (GoogDevice*)self;
  return GoogDevice_State_json_encode_callback_(context,
                                                (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogDevice_get_subtrait_(const IotaTrait* self,
                                           size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogDevice trait. */
static const IotaTraitVtable kGoogDevice_vtable = {
    .destroy = GoogDevice_destroy_,
    .dispatch = GoogDevice_dispatch_,
    .get_subtrait = GoogDevice_get_subtrait_,
    .encode_state = GoogDevice_encode_state_,
};

/** GoogDevice specific create method. */
GoogDevice* GoogDevice_create(const char* name, void* user_data) {
  GoogDevice* self = (GoogDevice*)IOTA_ALLOC(sizeof(GoogDevice));
  assert(self != NULL);

  *self = (GoogDevice){.base = iota_trait_create(
                           &kGoogDevice_vtable, name, "device",
                           iota_json_raw(kGoogDevice_JsonSchema), user_data)};

  return self;
}

/** GoogDevice specific destroy method. */
void GoogDevice_destroy(GoogDevice* self) {
  IOTA_FREE(self);
}

/** GoogDevice specific callback setter. */
void GoogDevice_set_callbacks(GoogDevice* self, GoogDevice_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogDevice_State* a, const GoogDevice_State* b) {
  if (strcmp(a->name, b->name) != 0) {
    return false;
  }
  if (strcmp(a->serial_number, b->serial_number) != 0) {
    return false;
  }
  if (strcmp(a->hardware_id, b->hardware_id) != 0) {
    return false;
  }
  if (strcmp(a->location, b->location) != 0) {
    return false;
  }
  if (strcmp(a->firmware_version, b->firmware_version) != 0) {
    return false;
  }
  if (strcmp(a->description, b->description) != 0) {
    return false;
  }
  return true;
}

void GoogDevice_set_state(GoogDevice* self, GoogDevice_State state) {
  if (!state_eq_(&self->state, &state)) {
    self->state = state;
    iota_trait_notify_state_change(&self->base);
  }
}

/** GoogDevice specific dispatch method. */
IotaStatus GoogDevice_dispatch(GoogDevice* self,
                               IotaTraitCommandContext* command,
                               IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "device.setConfig") ==
      0) {
    return GoogDevice_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogDevice_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"location\": {\"type\": "
    "\"string\"}, \"name\": {\"type\": \"string\"}, \"description\": "
    "{\"type\": \"string\"}}}}, \"state\": {\"name\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"serialNumber\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"hardwareId\": {\"type\": \"string\", "
    "\"isRequired\": true}, \"location\": {\"type\": \"string\"}, "
    "\"firmwareVersion\": {\"type\": \"string\", \"isRequired\": true}, "
    "\"description\": {\"type\": \"string\", \"isRequired\": true}}}";