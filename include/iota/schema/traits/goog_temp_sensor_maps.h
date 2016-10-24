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

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/schema/traits/goog_temp_sensor_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogTempSensor_State_ GoogTempSensor_State;

typedef void (*GoogTempSensor_State_OnChange)(GoogTempSensor_State* self,
                                              void* data);

/** Allocate and initialize a new GoogTempSensor_State instance. */
GoogTempSensor_State* GoogTempSensor_State_create(
    GoogTempSensor_State_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogTempSensor_State instance. */
void GoogTempSensor_State_destroy(GoogTempSensor_State* self);

/** Initializes the given GoogTempSensor_State instance. */
void GoogTempSensor_State_init(GoogTempSensor_State* self,
                               GoogTempSensor_State_OnChange on_change,
                               void* on_change_data);

/** De-initializes the given GoogTempSensor_State instance. */
void GoogTempSensor_State_deinit(GoogTempSensor_State* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogTempSensor_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogTempSensor_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogTempSensor_State_to_json(const GoogTempSensor_State* self,
                                        IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogTempSensor_State_update_from_json(GoogTempSensor_State* self,
                                                 const IotaConstBuffer* json);

// The GoogTempSensor_State_Data and GoogTempSensor_State structs should only be
// accessed through the macros defined in include/iota/map.h.

typedef struct {
  // This field should be accessed via IOTA_MAP_HAS, IOTA_MAP_GET,
  // IOTA_MAP_SET, and IOTA_MAP_DEL.
  float degrees_celsius;

  // This field should never be directly accessed.
  unsigned int has_degrees_celsius : 1;
} GoogTempSensor_State_Data;

struct GoogTempSensor_State_ {
  GoogTempSensor_State_Data data_;
  GoogTempSensor_State_OnChange on_change_;
  void* on_change_data_;

  void (*set_degrees_celsius_)(GoogTempSensor_State* self, const float value);

  void (*del_degrees_celsius_)(GoogTempSensor_State* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_SENSOR_MAPS_H_
