/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/component/hvac_subsystem_controller.proto

#include "iota/trait/gen/goog_hvac_subsystem_controller.h"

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

/** Root struct for the GoogHvacSubsystemController trait. */
struct GoogHvacSubsystemController_ {
  IotaTrait base;
  GoogHvacSubsystemController_State state;
  GoogHvacSubsystemController_Handlers handlers;
  GoogHvacSubsystemController_Subtraits subtraits;
};

/** Convert a GoogHvacSubsystemController_SubsystemState enum value to a string.
 */
const char* GoogHvacSubsystemController_SubsystemState_value_to_str(
    GoogHvacSubsystemController_SubsystemState value) {
  switch (value) {
    case 1:
      return "off";
    case 2:
      return "on";
    default:
      return "unknown";
  }
}

/** Convert a GoogHvacSubsystemController_SubsystemState enum string to a value.
 */
GoogHvacSubsystemController_SubsystemState
GoogHvacSubsystemController_SubsystemState_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "off") == 0) {
    return GoogHvacSubsystemController_SUBSYSTEM_STATE_OFF;
  }
  if (iota_const_buffer_strcmp(buffer, "on") == 0) {
    return GoogHvacSubsystemController_SUBSYSTEM_STATE_ON;
  }
  return (GoogHvacSubsystemController_SubsystemState)0;
}

/** Convert a GoogHvacSubsystemController_Errors enum value to a string. */
const char* GoogHvacSubsystemController_Errors_value_to_str(
    GoogHvacSubsystemController_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    case 3:
      return "invalidValue";
    case 4:
      return "invalidState";
    default:
      return "unknown";
  }
}

/** Convert a GoogHvacSubsystemController_Errors enum string to a value. */
GoogHvacSubsystemController_Errors
GoogHvacSubsystemController_Errors_str_to_value(const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogHvacSubsystemController_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "invalidValue") == 0) {
    return GoogHvacSubsystemController_ERROR_INVALID_VALUE;
  }
  if (iota_const_buffer_strcmp(buffer, "invalidState") == 0) {
    return GoogHvacSubsystemController_ERROR_INVALID_STATE;
  }
  return (GoogHvacSubsystemController_Errors)0;
}

/** Convert a GoogHvacSubsystemController_ControllerMode enum value to a string.
 */
const char* GoogHvacSubsystemController_ControllerMode_value_to_str(
    GoogHvacSubsystemController_ControllerMode value) {
  switch (value) {
    case 1:
      return "disabled";
    case 2:
      return "alwaysOn";
    case 3:
      return "auto";
    default:
      return "unknown";
  }
}

/** Convert a GoogHvacSubsystemController_ControllerMode enum string to a value.
 */
GoogHvacSubsystemController_ControllerMode
GoogHvacSubsystemController_ControllerMode_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "disabled") == 0) {
    return GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED;
  }
  if (iota_const_buffer_strcmp(buffer, "alwaysOn") == 0) {
    return GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON;
  }
  if (iota_const_buffer_strcmp(buffer, "auto") == 0) {
    return GoogHvacSubsystemController_CONTROLLER_MODE_AUTO;
  }
  return (GoogHvacSubsystemController_ControllerMode)0;
}

/**
 * Decode a GoogHvacSubsystemController_SetConfig_Params object from a tokenized
 * JSON
 * buffer.
 */
IotaStatus GoogHvacSubsystemController_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogHvacSubsystemController_SetConfig_Params* obj) {
  IotaField config_params_table[] = {
      iota_field_enum(
          "controllerMode", (int*)(&obj->controller_mode), kIotaFieldRequired,
          (EnumParserCallback)
              GoogHvacSubsystemController_ControllerMode_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** GoogHvacSubsystemController specific dispatch method. */
IotaStatus GoogHvacSubsystemController_SetConfig_dispatch_(
    GoogHvacSubsystemController* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result_buffer) {
  GoogHvacSubsystemController_SetConfig_Params params = {};
  GoogHvacSubsystemController_SetConfig_Results results = {};
  GoogHvacSubsystemController_Errors error;
  if (self->handlers.set_config != NULL) {
    IotaStatus status =
        GoogHvacSubsystemController_SetConfig_Params_jsmn_decode_(
            (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!is_iota_status_success(status)) {
      return status;
    }

    IotaTraitCallbackStatus callback_status =
        self->handlers.set_config(self, &params, &results, &error,
                                  iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status != kIotaTraitCallbackStatusSuccess) {
      IotaJsonObjectPair values[] = {
          iota_json_object_pair(
              "code",
              iota_json_string(
                  GoogHvacSubsystemController_Errors_value_to_str(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        return kIotaStatusTraitErrorEncodingFailure;
      }
      return kIotaStatusTraitCallbackFailure;
    } else {
      // No results
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s", "set_config");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  return kIotaStatusSuccess;
}

/** Iota JSON Encoder callback for GoogHvacSubsystemController_State. */
bool GoogHvacSubsystemController_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogHvacSubsystemController_State* obj =
      (const GoogHvacSubsystemController_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "controllerMode",
      iota_json_string(GoogHvacSubsystemController_ControllerMode_value_to_str(
          obj->controller_mode)));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair(
      "subsystemState",
      iota_json_string(GoogHvacSubsystemController_SubsystemState_value_to_str(
          obj->subsystem_state)));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("supportsModeDisabled",
                               iota_json_boolean(obj->supports_mode_disabled));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("supportsModeAlwaysOn",
                               iota_json_boolean(obj->supports_mode_always_on));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  pair = iota_json_object_pair("supportsModeAuto",
                               iota_json_boolean(obj->supports_mode_auto));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogHvacSubsystemController_State object from a tokenized JSON
 * buffer.
 */
IotaStatus GoogHvacSubsystemController_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogHvacSubsystemController_State* obj) {
  IotaField config_params_table[] = {
      iota_field_enum(
          "controllerMode", (int*)(&obj->controller_mode), kIotaFieldRequired,
          (EnumParserCallback)
              GoogHvacSubsystemController_ControllerMode_str_to_value),
      iota_field_enum(
          "subsystemState", (int*)(&obj->subsystem_state), kIotaFieldRequired,
          (EnumParserCallback)
              GoogHvacSubsystemController_SubsystemState_str_to_value),
      iota_field_boolean("supportsModeDisabled", &obj->supports_mode_disabled,
                         kIotaFieldRequired),
      iota_field_boolean("supportsModeAlwaysOn", &obj->supports_mode_always_on,
                         kIotaFieldRequired),
      iota_field_boolean("supportsModeAuto", &obj->supports_mode_auto,
                         kIotaFieldRequired),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogHvacSubsystemController_destroy_(IotaTrait* self) {
  GoogHvacSubsystemController_destroy((GoogHvacSubsystemController*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogHvacSubsystemController_dispatch_(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result) {
  return GoogHvacSubsystemController_dispatch(
      (GoogHvacSubsystemController*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogHvacSubsystemController_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogHvacSubsystemController* trait = (GoogHvacSubsystemController*)self;
  return GoogHvacSubsystemController_State_json_encode_callback_(
      context, (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogHvacSubsystemController_get_subtrait_(
    const IotaTrait* self,
    size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogHvacSubsystemController trait. */
static const IotaTraitVtable kGoogHvacSubsystemController_vtable = {
    .destroy = GoogHvacSubsystemController_destroy_,
    .dispatch = GoogHvacSubsystemController_dispatch_,
    .get_subtrait = GoogHvacSubsystemController_get_subtrait_,
    .encode_state = GoogHvacSubsystemController_encode_state_,
};

/** GoogHvacSubsystemController specific create method. */
GoogHvacSubsystemController* GoogHvacSubsystemController_create(
    const char* name,
    void* user_data) {
  GoogHvacSubsystemController* self = (GoogHvacSubsystemController*)IOTA_ALLOC(
      sizeof(GoogHvacSubsystemController));
  assert(self != NULL);

  *self = (GoogHvacSubsystemController){
      .base = iota_trait_create(
          &kGoogHvacSubsystemController_vtable, name, "hvacSubsystemController",
          iota_json_raw(kGoogHvacSubsystemController_JsonSchema), user_data)};

  return self;
}

/** GoogHvacSubsystemController specific destroy method. */
void GoogHvacSubsystemController_destroy(GoogHvacSubsystemController* self) {
  IOTA_FREE(self);
}

/** GoogHvacSubsystemController specific callback setter. */
void GoogHvacSubsystemController_set_callbacks(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogHvacSubsystemController_State* a,
                      const GoogHvacSubsystemController_State* b) {
  if (a->controller_mode != b->controller_mode) {
    return false;
  }
  if (a->subsystem_state != b->subsystem_state) {
    return false;
  }
  if (a->supports_mode_disabled != b->supports_mode_disabled) {
    return false;
  }
  if (a->supports_mode_always_on != b->supports_mode_always_on) {
    return false;
  }
  if (a->supports_mode_auto != b->supports_mode_auto) {
    return false;
  }
  return true;
}

void GoogHvacSubsystemController_set_state(
    GoogHvacSubsystemController* self,
    const GoogHvacSubsystemController_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogHvacSubsystemController_get_state(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_State* state) {
  *state = self->state;
}

/** GoogHvacSubsystemController specific dispatch method. */
IotaStatus GoogHvacSubsystemController_dispatch(
    GoogHvacSubsystemController* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "hvacSubsystemController.setConfig") == 0) {
    return GoogHvacSubsystemController_SetConfig_dispatch_(self, command,
                                                           result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kGoogHvacSubsystemController_JsonSchema[] =
    "{\"commands\": {\"setConfig\": {\"parameters\": {\"controllerMode\": "
    "{\"type\": \"string\", \"enum\": [\"disabled\", \"alwaysOn\", "
    "\"auto\"]}}}}, \"state\": {\"controllerMode\": {\"type\": \"string\", "
    "\"enum\": [\"disabled\", \"alwaysOn\", \"auto\"], \"isRequired\": true}, "
    "\"subsystemState\": {\"type\": \"string\", \"enum\": [\"off\", \"on\"], "
    "\"isRequired\": true}, \"supportsModeDisabled\": {\"type\": \"boolean\", "
    "\"isRequired\": true}, \"supportsModeAlwaysOn\": {\"type\": \"boolean\", "
    "\"isRequired\": true}, \"supportsModeAuto\": {\"type\": \"boolean\", "
    "\"isRequired\": true}}}";
