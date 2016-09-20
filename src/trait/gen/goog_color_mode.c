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
// SOURCE: gwv/goog/traits/color_mode.proto

#include "iota/trait/gen/goog_color_mode.h"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/status.h"

#include <assert.h>
#include <float.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "src/trait/trait.h"
#include "third_party/jsmn/jsmn.h"

/** Root struct for the GoogColorMode trait. */
struct GoogColorMode_ {
  IotaTrait base;
  GoogColorMode_State state;
  GoogColorMode_Handlers handlers;
};

/** Convert a GoogColorMode_ColorModeEnum enum value to a string. */
const char* GoogColorMode_ColorModeEnum_value_to_str(
    GoogColorMode_ColorModeEnum value) {
  switch (value) {
    case 1:
      return "colorXy";
    case 2:
      return "colorTemp";
    default:
      return "unknown";
  }
}

/** Convert a GoogColorMode_ColorModeEnum enum string to a value. */
GoogColorMode_ColorModeEnum GoogColorMode_ColorModeEnum_str_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "colorXy") == 0) {
    return GoogColorMode_COLOR_MODE_ENUM_COLOR_XY;
  }
  if (iota_const_buffer_strcmp(buffer, "colorTemp") == 0) {
    return GoogColorMode_COLOR_MODE_ENUM_COLOR_TEMP;
  }
  return (GoogColorMode_ColorModeEnum)0;
}

/** Iota JSON Encoder callback for GoogColorMode_State. */
bool GoogColorMode_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorMode_State* obj = (const GoogColorMode_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair(
      "mode",
      iota_json_string(GoogColorMode_ColorModeEnum_value_to_str(obj->mode)));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogColorMode_State object from a tokenized JSON buffer.
 */
IotaStatus GoogColorMode_State_jsmn_decode_(const IotaJsonContext* json_context,
                                            size_t parent_token,
                                            GoogColorMode_State* obj) {
  IotaField config_params_table[] = {
      iota_field_enum(
          "mode", (int*)(&obj->mode), kIotaFieldRequired,
          (EnumParserCallback)GoogColorMode_ColorModeEnum_str_to_value),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogColorMode_destroy_(IotaTrait* self) {
  GoogColorMode_destroy((GoogColorMode*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogColorMode_dispatch_(IotaTrait* self,
                                          IotaTraitCommandContext* command,
                                          IotaBuffer* result) {
  return GoogColorMode_dispatch((GoogColorMode*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogColorMode_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogColorMode* trait = (GoogColorMode*)self;
  return GoogColorMode_State_json_encode_callback_(context,
                                                   (void*)(&trait->state));
}

/** IotaTrait vtable for the GoogColorMode trait. */
static const IotaTraitVtable kGoogColorMode_vtable = {
    .destroy = GoogColorMode_destroy_,
    .dispatch = GoogColorMode_dispatch_,
    .encode_state = GoogColorMode_encode_state_,
};

/** GoogColorMode specific create method. */
GoogColorMode* GoogColorMode_create(const char* name, void* user_data) {
  GoogColorMode* self = (GoogColorMode*)IOTA_ALLOC(sizeof(GoogColorMode));
  assert(self != NULL);

  *self = (GoogColorMode){
      .base = iota_trait_create(
          &kGoogColorMode_vtable, kGoogColorMode_Id, kGoogColorMode_Name, name,
          iota_json_raw(kGoogColorMode_JsonSchema), user_data)};

  return self;
}

/** GoogColorMode specific destroy method. */
void GoogColorMode_destroy(GoogColorMode* self) {
  IOTA_FREE(self);
}

/** GoogColorMode specific callback setter. */
void GoogColorMode_set_callbacks(GoogColorMode* self,
                                 GoogColorMode_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogColorMode_State* a,
                      const GoogColorMode_State* b) {
  if (a->mode != b->mode) {
    return false;
  }
  return true;
}

void GoogColorMode_set_state(GoogColorMode* self,
                             const GoogColorMode_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogColorMode_get_state(GoogColorMode* self, GoogColorMode_State* state) {
  *state = self->state;
}

/** GoogColorMode specific dispatch method. */
IotaStatus GoogColorMode_dispatch(GoogColorMode* self,
                                  IotaTraitCommandContext* command,
                                  IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  return kIotaStatusTraitCommandNotFound;
}

const char kGoogColorMode_JsonSchema[] =
    "{\"state\": {\"mode\": {\"type\": \"string\", \"enum\": [\"colorXy\", "
    "\"colorTemp\"]}}}";
