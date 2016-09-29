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
// SOURCE: gwv/goog/traits/lock.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_LOCK_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_LOCK_MAPS_H_

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/trait/gen/goog_lock_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogLock_SetConfig_Params_Map_ GoogLock_SetConfig_Params_Map;

typedef void (*GoogLock_SetConfig_Params_Map_OnChange)(
    GoogLock_SetConfig_Params_Map* self,
    void* data);

/** Initializes the given GoogLock_SetConfig_Params instance. */
void GoogLock_SetConfig_Params_Map_init(
    GoogLock_SetConfig_Params_Map* self,
    GoogLock_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogLock_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogLock_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogLock_SetConfig_Params_Map_to_json(
    GoogLock_SetConfig_Params_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogLock_SetConfig_Params_Map_update_from_json(
    GoogLock_SetConfig_Params_Map* self,
    const IotaConstBuffer* json);

// The GoogLock_SetConfig_Params_Data and GoogLock_SetConfig_Params_Map structs
// should only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // This field should be accessed via IOTA_MAP_HAS, IOTA_MAP_GET,
  // IOTA_MAP_SET, and IOTA_MAP_DEL.
  GoogLock_LockedState locked_state;

  // This field should never be directly accessed.
  unsigned int has_locked_state : 1;
} GoogLock_SetConfig_Params_Data;

struct GoogLock_SetConfig_Params_Map_ {
  GoogLock_SetConfig_Params_Data data_;
  GoogLock_SetConfig_Params_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_locked_state_)(GoogLock_SetConfig_Params_Map* self,
                            const GoogLock_LockedState value);

  void (*del_locked_state_)(GoogLock_SetConfig_Params_Map* self);
};

typedef struct GoogLock_SetConfig_Results_Map_ GoogLock_SetConfig_Results_Map;

typedef void (*GoogLock_SetConfig_Results_Map_OnChange)(
    GoogLock_SetConfig_Results_Map* self,
    void* data);

/** Initializes the given GoogLock_SetConfig_Results instance. */
void GoogLock_SetConfig_Results_Map_init(
    GoogLock_SetConfig_Results_Map* self,
    GoogLock_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogLock_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogLock_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogLock_SetConfig_Results_Map_to_json(
    GoogLock_SetConfig_Results_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogLock_SetConfig_Results_Map_update_from_json(
    GoogLock_SetConfig_Results_Map* self,
    const IotaConstBuffer* json);

// The GoogLock_SetConfig_Results_Data and GoogLock_SetConfig_Results_Map
// structs should only be accessed through the macros defined in
// include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} GoogLock_SetConfig_Results_Data;

struct GoogLock_SetConfig_Results_Map_ {
  GoogLock_SetConfig_Results_Data data_;
  GoogLock_SetConfig_Results_Map_OnChange on_change_;
  void* on_change_data_;
};

typedef struct GoogLock_State_Map_ GoogLock_State_Map;

typedef void (*GoogLock_State_Map_OnChange)(GoogLock_State_Map* self,
                                            void* data);

/** Initializes the given GoogLock_State instance. */
void GoogLock_State_Map_init(GoogLock_State_Map* self,
                             GoogLock_State_Map_OnChange on_change,
                             void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogLock_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogLock_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogLock_State_Map_to_json(GoogLock_State_Map* self,
                                      IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogLock_State_Map_update_from_json(GoogLock_State_Map* self,
                                               const IotaConstBuffer* json);

// The GoogLock_State_Data and GoogLock_State_Map structs should only be
// accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  GoogLock_LockedState locked_state;
  bool is_locking_supported;

  // The following fields should never be directly accessed.
  unsigned int has_locked_state : 1;
  unsigned int has_is_locking_supported : 1;
} GoogLock_State_Data;

struct GoogLock_State_Map_ {
  GoogLock_State_Data data_;
  GoogLock_State_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_locked_state_)(GoogLock_State_Map* self,
                            const GoogLock_LockedState value);

  void (*del_locked_state_)(GoogLock_State_Map* self);

  void (*set_is_locking_supported_)(GoogLock_State_Map* self, const bool value);

  void (*del_is_locking_supported_)(GoogLock_State_Map* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_LOCK_MAPS_H_
