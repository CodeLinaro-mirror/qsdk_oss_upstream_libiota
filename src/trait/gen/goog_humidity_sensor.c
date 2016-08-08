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
// SOURCE: gwv/goog/component/humidity_sensor.proto

#include "iota/trait/gen/goog_humidity_sensor.h"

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

/** Root struct for the GoogHumiditySensor trait. */
struct GoogHumiditySensor_ {
  IotaTrait base;
  GoogHumiditySensor_State state;
  GoogHumiditySensor_Handlers handlers;
  GoogHumiditySensor_Subtraits subtraits;
};

/** Iota JSON Encoder callback for GoogHumiditySensor_State. */
bool GoogHumiditySensor_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogHumiditySensor_State* obj = (const GoogHumiditySensor_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("value", iota_json_float(obj->value));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogHumiditySensor_State object from a tokenized JSON buffer.
 */
IotaStatus GoogHumiditySensor_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogHumiditySensor_State* obj) {
  IotaField config_params_table[] = {
      iota_field_float("value", &obj->value, kIotaFieldRequired, 0, 1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogHumiditySensor_destroy_(IotaTrait* self) {
  GoogHumiditySensor_destroy((GoogHumiditySensor*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogHumiditySensor_dispatch_(IotaTrait* self,
                                               IotaTraitCommandContext* command,
                                               IotaBuffer* result) {
  return GoogHumiditySensor_dispatch((GoogHumiditySensor*)self, command,
                                     result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogHumiditySensor_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogHumiditySensor* trait = (GoogHumiditySensor*)self;
  return GoogHumiditySensor_State_json_encode_callback_(context,
                                                        (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogHumiditySensor_get_subtrait_(const IotaTrait* self,
                                                   size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogHumiditySensor trait. */
static const IotaTraitVtable kGoogHumiditySensor_vtable = {
    .destroy = GoogHumiditySensor_destroy_,
    .dispatch = GoogHumiditySensor_dispatch_,
    .get_subtrait = GoogHumiditySensor_get_subtrait_,
    .encode_state = GoogHumiditySensor_encode_state_,
};

/** GoogHumiditySensor specific create method. */
GoogHumiditySensor* GoogHumiditySensor_create(const char* name,
                                              void* user_data) {
  GoogHumiditySensor* self =
      (GoogHumiditySensor*)IOTA_ALLOC(sizeof(GoogHumiditySensor));
  assert(self != NULL);

  *self = (GoogHumiditySensor){
      .base = iota_trait_create(
          &kGoogHumiditySensor_vtable, name, "humiditySensor",
          iota_json_raw(kGoogHumiditySensor_JsonSchema), user_data)};

  return self;
}

/** GoogHumiditySensor specific destroy method. */
void GoogHumiditySensor_destroy(GoogHumiditySensor* self) {
  IOTA_FREE(self);
}

/** GoogHumiditySensor specific callback setter. */
void GoogHumiditySensor_set_callbacks(GoogHumiditySensor* self,
                                      GoogHumiditySensor_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogHumiditySensor_State* a,
                      const GoogHumiditySensor_State* b) {
  if (a->value != b->value) {
    return false;
  }
  return true;
}

void GoogHumiditySensor_set_state(GoogHumiditySensor* self,
                                  const GoogHumiditySensor_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogHumiditySensor_get_state(GoogHumiditySensor* self,
                                  GoogHumiditySensor_State* state) {
  *state = self->state;
}

/** GoogHumiditySensor specific dispatch method. */
IotaStatus GoogHumiditySensor_dispatch(GoogHumiditySensor* self,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  return kIotaStatusTraitCommandNotFound;
}

const char kGoogHumiditySensor_JsonSchema[] =
    "{\"state\": {\"value\": {\"type\": \"number\", \"maximum\": 1.0, "
    "\"minimum\": 0.0, \"isRequired\": true}}}";
