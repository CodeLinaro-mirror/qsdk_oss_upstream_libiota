// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/lock.proto

#include "iota/trait/gen/goog_lock.h"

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

/** Root struct for the GoogLock trait. */
struct GoogLock_ {
  IotaTrait base;
  GoogLock_State state;
  GoogLock_Handlers handlers;
  GoogLock_Subtraits subtraits;
};

/** Convert a GoogLock_LockedState enum value to a string. */
const char* GoogLock_LockedState_value_to_str(GoogLock_LockedState value) {
  switch (value) {
    case 1:
      return "locked";
    case 2:
      return "unlocked";
    case 3:
      return "partiallyLocked";
    default:
      return "unknown";
  }
}

/** Convert a GoogLock_LockedState enum string to a value. */
GoogLock_LockedState GoogLock_LockedState_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "locked") == 0) {
    return GoogLock_LOCKED_STATE_LOCKED;
  }
  if (iota_const_buffer_strcmp(buffer, "unlocked") == 0) {
    return GoogLock_LOCKED_STATE_UNLOCKED;
  }
  if (iota_const_buffer_strcmp(buffer, "partiallyLocked") == 0) {
    return GoogLock_LOCKED_STATE_PARTIALLY_LOCKED;
  }
  return (GoogLock_LockedState)0;
}

/** Convert a GoogLock_Errors enum value to a string. */
const char* GoogLock_Errors_value_to_str(GoogLock_Errors value) {
  switch (value) {
    case 1:
      return "jammed";
    case 2:
      return "lockingNotSupported";
    default:
      return "unknown";
  }
}

/** Convert a GoogLock_Errors enum string to a value. */
GoogLock_Errors GoogLock_Errors_str_to_value(const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "jammed") == 0) {
    return GoogLock_ERROR_JAMMED;
  }
  if (iota_const_buffer_strcmp(buffer, "lockingNotSupported") == 0) {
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
IotaStatus GoogLock_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogLock_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("locked_state", (int*)(&obj->locked_state),
                      kIotaFieldRequired,
                      (EnumParserCallback)GoogLock_LockedState_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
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
IotaStatus GoogLock_SetConfig_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogLock_SetConfig_Results* obj) {
  // No fields.
  return kIotaStatusSuccess;
}

/** GoogLock specific dispatch method. */
IotaStatus GoogLock_SetConfig_dispatch_(GoogLock* self,
                                        IotaTraitCommandContext* command,
                                        IotaBuffer* result_buffer) {
  GoogLock_SetConfig_Params params = {};
  GoogLock_SetConfig_Results results = {};
  GoogLock_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogLock_SetConfig_Params_jsmn_decode_(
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
              "code", iota_json_string(GoogLock_Errors_value_to_str(error))),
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
IotaStatus GoogLock_State_jsmn_decode_(const IotaJsonContext* json_context,
                                       size_t parent_token,
                                       GoogLock_State* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("locked_state", (int*)(&obj->locked_state),
                      kIotaFieldRequired,
                      (EnumParserCallback)GoogLock_LockedState_str_to_value),
      iota_field_boolean("is_locking_supported", &obj->is_locking_supported,
                         kIotaFieldRequired),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogLock_destroy_(IotaTrait* self) {
  GoogLock_destroy((GoogLock*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogLock_dispatch_(IotaTrait* self,
                                     IotaTraitCommandContext* command,
                                     IotaBuffer* result) {
  return GoogLock_dispatch((GoogLock*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogLock_encode_state_(const IotaTrait* self,
                                   IotaJsonObjectCallbackContext* context) {
  GoogLock* trait = (GoogLock*)self;
  return GoogLock_State_json_encode_callback_(context, (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogLock_get_subtrait_(const IotaTrait* self, size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogLock trait. */
static const IotaTraitVtable kGoogLock_vtable = {
    .destroy = GoogLock_destroy_,
    .dispatch = GoogLock_dispatch_,
    .get_subtrait = GoogLock_get_subtrait_,
    .encode_state = GoogLock_encode_state_,
};

/** GoogLock specific create method. */
GoogLock* GoogLock_create(const char* name, void* user_data) {
  GoogLock* self = (GoogLock*)IOTA_ALLOC(sizeof(GoogLock));
  assert(self != NULL);

  *self = (GoogLock){.base = iota_trait_create(
                         &kGoogLock_vtable, name, "lock",
                         iota_json_raw(kGoogLock_JsonSchema), user_data)};

  return self;
}

/** GoogLock specific destroy method. */
void GoogLock_destroy(GoogLock* self) {
  IOTA_FREE(self);
}

/** GoogLock specific callback setter. */
void GoogLock_set_callbacks(GoogLock* self, GoogLock_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogLock_State* a, const GoogLock_State* b) {
  if (a->locked_state != b->locked_state) {
    return false;
  }
  if (a->is_locking_supported != b->is_locking_supported) {
    return false;
  }
  return true;
}

void GoogLock_set_state(GoogLock* self, GoogLock_State state) {
  if (!state_eq_(&self->state, &state)) {
    self->state = state;
    iota_trait_notify_state_change(&self->base);
  }
}

/** GoogLock specific dispatch method. */
IotaStatus GoogLock_dispatch(GoogLock* self,
                             IotaTraitCommandContext* command,
                             IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "lock.setConfig") == 0) {
    return GoogLock_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogLock_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"lockedState\": "
    "{\"type\": \"string\", \"enum\": [\"locked\", \"unlocked\", "
    "\"partiallyLocked\"]}}}}, \"state\": {\"lockedState\": {\"type\": "
    "\"string\", \"enum\": [\"locked\", \"unlocked\", \"partiallyLocked\"], "
    "\"isRequired\": true}, \"isLockingSupported\": {\"type\": \"boolean\", "
    "\"isRequired\": true}}}";