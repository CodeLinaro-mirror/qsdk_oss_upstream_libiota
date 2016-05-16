// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/on_off.proto

#include "iota/trait/gen/goog_on_off.h"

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

/** Root struct for the GoogOnOff trait. */
struct GoogOnOff_ {
  IotaTrait base;
  GoogOnOff_State state;
  GoogOnOff_Handlers handlers;
  GoogOnOff_Subtraits subtraits;
};

/** Convert a GoogOnOff_Errors enum value to a string. */
const char* GoogOnOff_Errors_value_to_str(GoogOnOff_Errors value) {
  switch (value) {
    default:
      return "unknown";
  }
}

/** Convert a GoogOnOff_Errors enum string to a value. */
GoogOnOff_Errors GoogOnOff_Errors_str_to_value(const IotaConstBuffer* buffer) {
  return (GoogOnOff_Errors)0;
}

/** Convert a GoogOnOff_OnOffState enum value to a string. */
const char* GoogOnOff_OnOffState_value_to_str(GoogOnOff_OnOffState value) {
  switch (value) {
    case 1:
      return "on";
    case 2:
      return "off";
    default:
      return "unknown";
  }
}

/** Convert a GoogOnOff_OnOffState enum string to a value. */
GoogOnOff_OnOffState GoogOnOff_OnOffState_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "on") == 0) {
    return GoogOnOff_ON_OFF_STATE_ON;
  }
  if (iota_const_buffer_strcmp(buffer, "off") == 0) {
    return GoogOnOff_ON_OFF_STATE_OFF;
  }
  return (GoogOnOff_OnOffState)0;
}

/** Iota JSON Encoder callback for GoogOnOff_SetConfig_Params. */
bool GoogOnOff_SetConfig_Params_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogOnOff_SetConfig_Params* obj =
      (const GoogOnOff_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "state", iota_json_string(GoogOnOff_OnOffState_value_to_str(obj->state)));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogOnOff_SetConfig_Params object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogOnOff_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogOnOff_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("state", (int*)(&obj->state), kIotaFieldRequired,
                      (EnumParserCallback)GoogOnOff_OnOffState_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Iota JSON Encoder callback for GoogOnOff_SetConfig_Results. */
bool GoogOnOff_SetConfig_Results_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogOnOff_SetConfig_Results object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogOnOff_SetConfig_Results_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogOnOff_SetConfig_Results* obj) {
  // No fields.
  return kIotaStatusSuccess;
}

/** GoogOnOff specific dispatch method. */
IotaStatus GoogOnOff_SetConfig_dispatch_(GoogOnOff* self,
                                         IotaTraitCommandContext* command,
                                         IotaBuffer* result_buffer) {
  GoogOnOff_SetConfig_Params params = {};
  GoogOnOff_SetConfig_Results results = {};
  GoogOnOff_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status = GoogOnOff_SetConfig_Params_jsmn_decode_(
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
              "code", iota_json_string(GoogOnOff_Errors_value_to_str(error))),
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

/** Iota JSON Encoder callback for GoogOnOff_State. */
bool GoogOnOff_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogOnOff_State* obj = (const GoogOnOff_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "state", iota_json_string(GoogOnOff_OnOffState_value_to_str(obj->state)));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogOnOff_State object from a tokenized JSON buffer.
 */
IotaStatus GoogOnOff_State_jsmn_decode_(const IotaJsonContext* json_context,
                                        size_t parent_token,
                                        GoogOnOff_State* obj) {
  IotaField config_params_table[] = {
      iota_field_enum("state", (int*)(&obj->state), kIotaFieldRequired,
                      (EnumParserCallback)GoogOnOff_OnOffState_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogOnOff_destroy_(IotaTrait* self) {
  GoogOnOff_destroy((GoogOnOff*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogOnOff_dispatch_(IotaTrait* self,
                                      IotaTraitCommandContext* command,
                                      IotaBuffer* result) {
  return GoogOnOff_dispatch((GoogOnOff*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogOnOff_encode_state_(const IotaTrait* self,
                                    IotaJsonObjectCallbackContext* context) {
  GoogOnOff* trait = (GoogOnOff*)self;
  return GoogOnOff_State_json_encode_callback_(context, (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogOnOff_get_subtrait_(const IotaTrait* self, size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogOnOff trait. */
static const IotaTraitVtable kGoogOnOff_vtable = {
    .destroy = GoogOnOff_destroy_,
    .dispatch = GoogOnOff_dispatch_,
    .get_subtrait = GoogOnOff_get_subtrait_,
    .encode_state = GoogOnOff_encode_state_,
};

/** GoogOnOff specific create method. */
GoogOnOff* GoogOnOff_create(const char* name, void* user_data) {
  GoogOnOff* self = (GoogOnOff*)IOTA_ALLOC(sizeof(GoogOnOff));
  assert(self != NULL);

  *self = (GoogOnOff){.base = iota_trait_create(
                          &kGoogOnOff_vtable, name, "onOff",
                          iota_json_raw(kGoogOnOff_JsonSchema), user_data)};

  return self;
}

/** GoogOnOff specific destroy method. */
void GoogOnOff_destroy(GoogOnOff* self) {
  IOTA_FREE(self);
}

/** GoogOnOff specific callback setter. */
void GoogOnOff_set_callbacks(GoogOnOff* self, GoogOnOff_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogOnOff_State* a, const GoogOnOff_State* b) {
  if (a->state != b->state) {
    return false;
  }
  return true;
}

void GoogOnOff_set_state(GoogOnOff* self, GoogOnOff_State state) {
  if (!state_eq_(&self->state, &state)) {
    self->state = state;
    iota_trait_notify_state_change(&self->base);
  }
}

/** GoogOnOff specific dispatch method. */
IotaStatus GoogOnOff_dispatch(GoogOnOff* self,
                              IotaTraitCommandContext* command,
                              IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name, "onOff.setConfig") ==
      0) {
    return GoogOnOff_SetConfig_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogOnOff_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"state\": {\"type\": "
    "\"string\", \"enum\": [\"on\", \"off\"]}}}}, \"state\": {\"state\": "
    "{\"type\": \"string\", \"enum\": [\"on\", \"off\"], \"isRequired\": "
    "true}}}";