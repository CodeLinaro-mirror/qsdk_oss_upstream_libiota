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
// SOURCE: gwv/goog/component/temp_sensor.proto

#include "iota/trait/gen/goog_temp_sensor.h"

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

/** Root struct for the GoogTempSensor trait. */
struct GoogTempSensor_ {
  IotaTrait base;
  GoogTempSensor_State state;
  GoogTempSensor_Handlers handlers;
  GoogTempSensor_Subtraits subtraits;
};

/** Iota JSON Encoder callback for GoogTempSensor_State. */
bool GoogTempSensor_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempSensor_State* obj = (const GoogTempSensor_State*)data;
  IotaJsonObjectPair pair = {};

  pair = iota_json_object_pair("degreesCelsius",
                               iota_json_float(obj->degrees_celsius));
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

  return true;
}

/**
 * Decode a GoogTempSensor_State object from a tokenized JSON buffer.
 */
IotaStatus GoogTempSensor_State_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogTempSensor_State* obj) {
  IotaField config_params_table[] = {
      iota_field_float("degreesCelsius", &obj->degrees_celsius,
                       kIotaFieldRequired, 0, 1),
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
}

/** Generic destroy callback for the IotaTrait vtable. */
static void GoogTempSensor_destroy_(IotaTrait* self) {
  GoogTempSensor_destroy((GoogTempSensor*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus GoogTempSensor_dispatch_(IotaTrait* self,
                                           IotaTraitCommandContext* command,
                                           IotaBuffer* result) {
  return GoogTempSensor_dispatch((GoogTempSensor*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool GoogTempSensor_encode_state_(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  GoogTempSensor* trait = (GoogTempSensor*)self;
  return GoogTempSensor_State_json_encode_callback_(context,
                                                    (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* GoogTempSensor_get_subtrait_(const IotaTrait* self,
                                               size_t index) {
  return NULL;
}

/** IotaTrait vtable for the GoogTempSensor trait. */
static const IotaTraitVtable kGoogTempSensor_vtable = {
    .destroy = GoogTempSensor_destroy_,
    .dispatch = GoogTempSensor_dispatch_,
    .get_subtrait = GoogTempSensor_get_subtrait_,
    .encode_state = GoogTempSensor_encode_state_,
};

/** GoogTempSensor specific create method. */
GoogTempSensor* GoogTempSensor_create(const char* name, void* user_data) {
  GoogTempSensor* self = (GoogTempSensor*)IOTA_ALLOC(sizeof(GoogTempSensor));
  assert(self != NULL);

  *self = (GoogTempSensor){
      .base = iota_trait_create(&kGoogTempSensor_vtable, name, "tempSensor",
                                iota_json_raw(kGoogTempSensor_JsonSchema),
                                user_data)};

  return self;
}

/** GoogTempSensor specific destroy method. */
void GoogTempSensor_destroy(GoogTempSensor* self) {
  IOTA_FREE(self);
}

/** GoogTempSensor specific callback setter. */
void GoogTempSensor_set_callbacks(GoogTempSensor* self,
                                  GoogTempSensor_Handlers handlers) {
  self->handlers = handlers;
}

/** State change detector. */
static bool state_eq_(const GoogTempSensor_State* a,
                      const GoogTempSensor_State* b) {
  if (a->degrees_celsius != b->degrees_celsius) {
    return false;
  }
  return true;
}

void GoogTempSensor_set_state(GoogTempSensor* self,
                              const GoogTempSensor_State* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void GoogTempSensor_get_state(GoogTempSensor* self,
                              GoogTempSensor_State* state) {
  *state = self->state;
}

/** GoogTempSensor specific dispatch method. */
IotaStatus GoogTempSensor_dispatch(GoogTempSensor* self,
                                   IotaTraitCommandContext* command,
                                   IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  return kIotaStatusTraitCommandNotFound;
}

const char kGoogTempSensor_JsonSchema[] =
    "{\"state\": {\"degreesCelsius\": {\"type\": \"number\", \"isRequired\": "
    "true}}}";
