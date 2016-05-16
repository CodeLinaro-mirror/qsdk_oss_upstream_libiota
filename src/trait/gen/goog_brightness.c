// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/brightness.proto

#include "iota/trait/gen/goog_brightness.h"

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

/** Root struct for the GoogBrightness trait. */
struct GoogBrightness_ {
  IotaTrait base;
  GoogBrightness_State state;
  GoogBrightness_Handlers handlers;
  GoogBrightness_Subtraits subtraits;
};

/** Convert a GoogBrightness_Errors enum value to a string. */
const char* GoogBrightness_Errors_value_to_str(GoogBrightness_Errors value) {
  switch (value) {
    default:
      return "unknown";
  }
}

/** Convert a GoogBrightness_Errors enum string to a value. */
GoogBrightness_Errors GoogBrightness_Errors_str_to_value(
    const IotaConstBuffer* buffer) {
  return (GoogBrightness_Errors)0;
}

/** Iota JSON Encoder callback for GoogBrightness_SetConfig_Params. */
bool GoogBrightness_SetConfig_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogBrightness_SetConfig_Params* obj =
      (const GoogBrightness_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("brightness", iota_json_float(obj->brightness));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogBrightness_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogBrightness_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBrightness_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_float("brightness", &obj->brightness, kIotaFieldRequired, 0,
                       1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Iota JSON Encoder callback for GoogBrightness_SetConfig_Results. */
bool GoogBrightness_SetConfig_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogBrightness_SetConfig_Results object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogBrightness_SetConfig_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBrightness_SetConfig_Results* obj) {
  // No fields.
  return kIotaStatusSuccess;
}

/** GoogBrightness specific dispatch method. */
IotaStatus GoogBrightness_SetConfig_dispatch_(GoogBrightness* self,
                                              IotaTraitCommandContext* command,
                                              IotaBuffer* result_buffer) {
  GoogBrightness_SetConfig_Params params = {};
  GoogBrightness_SetConfig_Results results = {};
  GoogBrightness_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogBrightness_SetConfig_Params_jsmn_decode_(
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
              "code",
              iota_json_string(GoogBrightness_Errors_value_to_str(error))),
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

/** Iota JSON Encoder callback for GoogBrightness_State. */
bool GoogBrightness_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogBrightness_State* obj = (const GoogBrightness_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("brightness", iota_json_float(obj->brightness));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogBrightness_State object from a tokenized JSON buffer.
 */
IotaStatus GoogBrightness_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBrightness_State* obj) {
  IotaField config_params_table[] = {
      iota_field_float("brightness", &obj->brightness, kIotaFieldRequired, 0,
                       1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogBrightness_destroy_(IotaTrait* self) {
  GoogBrightness_destroy((GoogBrightness*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogBrightness_dispatch_(IotaTrait* self,
                                           IotaTraitCommandContext* command,
                                           IotaBuffer* result) {
  return GoogBrightness_dispatch((GoogBrightness*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogBrightness_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogBrightness* trait = (GoogBrightness*)self;
  return GoogBrightness_State_json_encode_callback_(context,
                                                    (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogBrightness_get_subtrait_(const IotaTrait* self,
                                               size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogBrightness trait. */
static const IotaTraitVtable kGoogBrightness_vtable = {
    .destroy = GoogBrightness_destroy_,
    .dispatch = GoogBrightness_dispatch_,
    .get_subtrait = GoogBrightness_get_subtrait_,
    .encode_state = GoogBrightness_encode_state_,
};

/** GoogBrightness specific create method. */
GoogBrightness* GoogBrightness_create(const char* name, void* user_data) {
  GoogBrightness* self = (GoogBrightness*)IOTA_ALLOC(sizeof(GoogBrightness));
  assert(self != NULL);

  *self = (GoogBrightness){
      .base = iota_trait_create(&kGoogBrightness_vtable, name, "brightness",
                                iota_json_raw(kGoogBrightness_JsonSchema),
                                user_data)};

  return self;
}

/** GoogBrightness specific destroy method. */
void GoogBrightness_destroy(GoogBrightness* self) {
  IOTA_FREE(self);
}

/** GoogBrightness specific callback setter. */
void GoogBrightness_set_callbacks(GoogBrightness* self,
                                  GoogBrightness_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogBrightness_State* a,
                      const GoogBrightness_State* b) {
  if (a->brightness != b->brightness) {
    return false;
  }
  return true;
}

void GoogBrightness_set_state(GoogBrightness* self,
                              GoogBrightness_State state) {
  if (!state_eq_(&self->state, &state)) {
    self->state = state;
    iota_trait_notify_state_change(&self->base);
  }
}

/** GoogBrightness specific dispatch method. */
IotaStatus GoogBrightness_dispatch(GoogBrightness* self,
                                   IotaTraitCommandContext* command,
                                   IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "brightness.setConfig") == 0) {
    return GoogBrightness_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogBrightness_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"brightness\": "
    "{\"type\": \"number\", \"maximum\": 1.0, \"minimum\": 0.0}}}}, \"state\": "
    "{\"brightness\": {\"type\": \"number\", \"maximum\": 1.0, \"minimum\": "
    "0.0, \"isRequired\": true}}}";