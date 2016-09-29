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
// SOURCE: gwv/goog/traits/device.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_DEVICE_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_DEVICE_MAPS_H_

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/trait/gen/goog_device_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogDevice_SetConfig_Params_Map_ GoogDevice_SetConfig_Params_Map;

typedef void (*GoogDevice_SetConfig_Params_Map_OnChange)(
    GoogDevice_SetConfig_Params_Map* self,
    void* data);

/** Initializes the given GoogDevice_SetConfig_Params instance. */
void GoogDevice_SetConfig_Params_Map_init(
    GoogDevice_SetConfig_Params_Map* self,
    GoogDevice_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogDevice_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogDevice_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogDevice_SetConfig_Params_Map_to_json(
    GoogDevice_SetConfig_Params_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogDevice_SetConfig_Params_Map_update_from_json(
    GoogDevice_SetConfig_Params_Map* self,
    const IotaConstBuffer* json);

#ifndef GoogDevice_SetConfig_Params_SIZEOF_NAME
#define GoogDevice_SetConfig_Params_SIZEOF_NAME 256
#endif

#ifndef GoogDevice_SetConfig_Params_SIZEOF_LOCATION
#define GoogDevice_SetConfig_Params_SIZEOF_LOCATION 256
#endif

#ifndef GoogDevice_SetConfig_Params_SIZEOF_DESCRIPTION
#define GoogDevice_SetConfig_Params_SIZEOF_DESCRIPTION 256
#endif

// The GoogDevice_SetConfig_Params_Data and GoogDevice_SetConfig_Params_Map
// structs should only be accessed through the macros defined in
// include/iota/map.h.

typedef struct {
  // These 3 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  char name[GoogDevice_SetConfig_Params_SIZEOF_NAME];
  char location[GoogDevice_SetConfig_Params_SIZEOF_LOCATION];
  char description[GoogDevice_SetConfig_Params_SIZEOF_DESCRIPTION];

  // The following fields should never be directly accessed.
  unsigned int has_name : 1;
  unsigned int has_location : 1;
  unsigned int has_description : 1;
} GoogDevice_SetConfig_Params_Data;

struct GoogDevice_SetConfig_Params_Map_ {
  GoogDevice_SetConfig_Params_Data data_;
  GoogDevice_SetConfig_Params_Map_OnChange on_change_;
  void* on_change_data_;

  size_t (*set_name_)(GoogDevice_SetConfig_Params_Map* self, const char* value);

  void (*del_name_)(GoogDevice_SetConfig_Params_Map* self);

  size_t (*set_location_)(GoogDevice_SetConfig_Params_Map* self,
                          const char* value);

  void (*del_location_)(GoogDevice_SetConfig_Params_Map* self);

  size_t (*set_description_)(GoogDevice_SetConfig_Params_Map* self,
                             const char* value);

  void (*del_description_)(GoogDevice_SetConfig_Params_Map* self);
};

typedef struct GoogDevice_SetConfig_Results_Map_
    GoogDevice_SetConfig_Results_Map;

typedef void (*GoogDevice_SetConfig_Results_Map_OnChange)(
    GoogDevice_SetConfig_Results_Map* self,
    void* data);

/** Initializes the given GoogDevice_SetConfig_Results instance. */
void GoogDevice_SetConfig_Results_Map_init(
    GoogDevice_SetConfig_Results_Map* self,
    GoogDevice_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogDevice_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogDevice_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogDevice_SetConfig_Results_Map_to_json(
    GoogDevice_SetConfig_Results_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogDevice_SetConfig_Results_Map_update_from_json(
    GoogDevice_SetConfig_Results_Map* self,
    const IotaConstBuffer* json);

// The GoogDevice_SetConfig_Results_Data and GoogDevice_SetConfig_Results_Map
// structs should only be accessed through the macros defined in
// include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} GoogDevice_SetConfig_Results_Data;

struct GoogDevice_SetConfig_Results_Map_ {
  GoogDevice_SetConfig_Results_Data data_;
  GoogDevice_SetConfig_Results_Map_OnChange on_change_;
  void* on_change_data_;
};

typedef struct GoogDevice_State_Map_ GoogDevice_State_Map;

typedef void (*GoogDevice_State_Map_OnChange)(GoogDevice_State_Map* self,
                                              void* data);

/** Initializes the given GoogDevice_State instance. */
void GoogDevice_State_Map_init(GoogDevice_State_Map* self,
                               GoogDevice_State_Map_OnChange on_change,
                               void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogDevice_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogDevice_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogDevice_State_Map_to_json(GoogDevice_State_Map* self,
                                        IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogDevice_State_Map_update_from_json(GoogDevice_State_Map* self,
                                                 const IotaConstBuffer* json);

#ifndef GoogDevice_State_SIZEOF_NAME
#define GoogDevice_State_SIZEOF_NAME 256
#endif

#ifndef GoogDevice_State_SIZEOF_LOCATION
#define GoogDevice_State_SIZEOF_LOCATION 256
#endif

#ifndef GoogDevice_State_SIZEOF_DESCRIPTION
#define GoogDevice_State_SIZEOF_DESCRIPTION 256
#endif

#ifndef GoogDevice_State_SIZEOF_SERIAL_NUMBER
#define GoogDevice_State_SIZEOF_SERIAL_NUMBER 256
#endif

#ifndef GoogDevice_State_SIZEOF_HARDWARE_ID
#define GoogDevice_State_SIZEOF_HARDWARE_ID 256
#endif

#ifndef GoogDevice_State_SIZEOF_FIRMWARE_VERSION
#define GoogDevice_State_SIZEOF_FIRMWARE_VERSION 256
#endif

// The GoogDevice_State_Data and GoogDevice_State_Map structs should only be
// accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 6 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  char name[GoogDevice_State_SIZEOF_NAME];
  char location[GoogDevice_State_SIZEOF_LOCATION];
  char description[GoogDevice_State_SIZEOF_DESCRIPTION];
  char serial_number[GoogDevice_State_SIZEOF_SERIAL_NUMBER];
  char hardware_id[GoogDevice_State_SIZEOF_HARDWARE_ID];
  char firmware_version[GoogDevice_State_SIZEOF_FIRMWARE_VERSION];

  // The following fields should never be directly accessed.
  unsigned int has_name : 1;
  unsigned int has_location : 1;
  unsigned int has_description : 1;
  unsigned int has_serial_number : 1;
  unsigned int has_hardware_id : 1;
  unsigned int has_firmware_version : 1;
} GoogDevice_State_Data;

struct GoogDevice_State_Map_ {
  GoogDevice_State_Data data_;
  GoogDevice_State_Map_OnChange on_change_;
  void* on_change_data_;

  size_t (*set_name_)(GoogDevice_State_Map* self, const char* value);

  void (*del_name_)(GoogDevice_State_Map* self);

  size_t (*set_location_)(GoogDevice_State_Map* self, const char* value);

  void (*del_location_)(GoogDevice_State_Map* self);

  size_t (*set_description_)(GoogDevice_State_Map* self, const char* value);

  void (*del_description_)(GoogDevice_State_Map* self);

  size_t (*set_serial_number_)(GoogDevice_State_Map* self, const char* value);

  void (*del_serial_number_)(GoogDevice_State_Map* self);

  size_t (*set_hardware_id_)(GoogDevice_State_Map* self, const char* value);

  void (*del_hardware_id_)(GoogDevice_State_Map* self);

  size_t (*set_firmware_version_)(GoogDevice_State_Map* self,
                                  const char* value);

  void (*del_firmware_version_)(GoogDevice_State_Map* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_DEVICE_MAPS_H_
