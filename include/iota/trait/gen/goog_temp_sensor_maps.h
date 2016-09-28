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
// SOURCE: gwv/goog/traits/temp_sensor.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_SENSOR_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_SENSOR_MAPS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/trait/gen/goog_temp_sensor_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogTempSensor_State_Map_ GoogTempSensor_State_Map;

typedef void (*GoogTempSensor_State_Map_OnChange)(
    GoogTempSensor_State_Map* self,
    void* data);

/** Initializes the given GoogTempSensor_State instance. */
void GoogTempSensor_State_Map_init(GoogTempSensor_State_Map* self,
                                   GoogTempSensor_State_Map_OnChange on_change,
                                   void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogTempSensor_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/** Decode tokenized JSON into this map. */
IotaStatus GoogTempSensor_State_json_decode(const IotaJsonContext* json_context,
                                            size_t parent_token,
                                            GoogTempSensor_State_Map* self);

// The GoogTempSensor_State_Data and GoogTempSensor_State_Map structs should
// only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // This field name can be passed to IOTA_MAP_HAS, IOTA_MAP_GET,
  // IOTA_MAP_SET, and IOTA_MAP_DEL.
  float degrees_celsius;
  unsigned int has_degrees_celsius : 1;
} GoogTempSensor_State_Data;

struct GoogTempSensor_State_Map_ {
  GoogTempSensor_State_Data data_;
  GoogTempSensor_State_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_degrees_celsius_)(GoogTempSensor_State_Map* self,
                               const float value);

  void (*del_degrees_celsius_)(GoogTempSensor_State_Map* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_SENSOR_MAPS_H_
