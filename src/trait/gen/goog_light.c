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
// SOURCE: gwv/goog/device/light.proto

#include "iota/trait/gen/goog_light.h"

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

/** Root struct for the GoogLight trait. */
struct GoogLight_ {
  IotaTrait base;
  GoogLight_State state;
  GoogLight_Handlers handlers;
  GoogLight_Subtraits subtraits;
};

/** Iota JSON Encoder callback for GoogLight_State. */
bool GoogLight_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.

  return true;
}

/**
 * Decode a GoogLight_State object from a tokenized JSON buffer.
 */
IotaStatus GoogLight_State_jsmn_decode_(const IotaJsonContext* json_context,
                                        size_t parent_token,
                                        GoogLight_State* obj) {
  // No fields.
  return kIotaStatusSuccess;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogLight_destroy_(IotaTrait* self) {
  GoogLight_destroy((GoogLight*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogLight_dispatch_(IotaTrait* self,
                                      IotaTraitCommandContext* command,
                                      IotaBuffer* result) {
  return GoogLight_dispatch((GoogLight*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogLight_encode_state_(const IotaTrait* self,
                                    IotaJsonObjectCallbackContext* context) {
  GoogLight* trait = (GoogLight*)self;
  return GoogLight_State_json_encode_callback_(context, (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogLight_get_subtrait_(const IotaTrait* self, size_t index) {
  GoogLight* trait = (GoogLight*)self;
  switch (index) {
    case 0:
      return (IotaTrait*)trait->subtraits.power_switch;
    case 1:
      return (IotaTrait*)trait->subtraits.dimmer;
    case 2:
      return (IotaTrait*)trait->subtraits.color;
    default:
      return NULL;
  }
}

/** IotaTrait vtable for the GoogLight trait. */
static const IotaTraitVtable kGoogLight_vtable = {
    .destroy = GoogLight_destroy_,
    .dispatch = GoogLight_dispatch_,
    .get_subtrait = GoogLight_get_subtrait_,
    .encode_state = GoogLight_encode_state_,
};

/** GoogLight specific create method. */
GoogLight* GoogLight_create(const char* name, void* user_data) {
  GoogLight* self = (GoogLight*)IOTA_ALLOC(sizeof(GoogLight));
  assert(self != NULL);

  self->subtraits.power_switch = GoogOnOff_create("power_switch", user_data);
  self->subtraits.dimmer = GoogBrightness_create("dimmer", user_data);
  self->subtraits.color = GoogColorXY_create("color", user_data);
  *self = (GoogLight){.base = iota_trait_create(
                          &kGoogLight_vtable, name, "light",
                          iota_json_raw(kGoogLight_JsonSchema), user_data)};

  return self;
}

/** GoogLight specific destroy method. */
void GoogLight_destroy(GoogLight* self) {
  GoogOnOff_destroy(self->subtraits.power_switch);
  GoogBrightness_destroy(self->subtraits.dimmer);
  GoogColorXY_destroy(self->subtraits.color);
  IOTA_FREE(self);
}

/** GoogLight specific callback setter. */
void GoogLight_set_callbacks(GoogLight* self, GoogLight_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogLight_State* a, const GoogLight_State* b) {
  // No state fields.
  return true;
}

void GoogLight_set_state(GoogLight* self, const GoogLight_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogLight_get_state(GoogLight* self, GoogLight_State* state) {
  *state = self->state;
}

/** GoogLight specific dispatch method. */
IotaStatus GoogLight_dispatch(GoogLight* self,
                              IotaTraitCommandContext* command,
                              IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    if (iota_const_buffer_strcmp(
            &command->component_name,
            iota_trait_get_name((IotaTrait*)self->subtraits.power_switch)) ==
        0) {
      return GoogOnOff_dispatch(self->subtraits.power_switch, command, result);
    }
    if (iota_const_buffer_strcmp(
            &command->component_name,
            iota_trait_get_name((IotaTrait*)self->subtraits.dimmer)) == 0) {
      return GoogBrightness_dispatch(self->subtraits.dimmer, command, result);
    }
    if (iota_const_buffer_strcmp(
            &command->component_name,
            iota_trait_get_name((IotaTrait*)self->subtraits.color)) == 0) {
      return GoogColorXY_dispatch(self->subtraits.color, command, result);
    }
    return kIotaStatusTraitComponentNotFound;
  }

  return kIotaStatusTraitCommandNotFound;
}

const char kGoogLight_JsonSchema[] = "{}";
