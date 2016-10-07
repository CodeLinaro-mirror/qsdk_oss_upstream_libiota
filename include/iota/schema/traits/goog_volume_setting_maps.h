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
// SOURCE: gwv/goog/traits/volume_setting.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_VOLUME_SETTING_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_VOLUME_SETTING_MAPS_H_

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/schema/traits/goog_volume_setting_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogVolumeSetting_SetConfig_Params_
    GoogVolumeSetting_SetConfig_Params;

typedef void (*GoogVolumeSetting_SetConfig_Params_OnChange)(
    GoogVolumeSetting_SetConfig_Params* self,
    void* data);

/** Allocate and initialize a new GoogVolumeSetting_SetConfig_Params instance.
 */
GoogVolumeSetting_SetConfig_Params* GoogVolumeSetting_SetConfig_Params_create(
    GoogVolumeSetting_SetConfig_Params_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVolumeSetting_SetConfig_Params
 * instance. */
void GoogVolumeSetting_SetConfig_Params_destroy(
    GoogVolumeSetting_SetConfig_Params* self);

/** Initializes the given GoogVolumeSetting_SetConfig_Params instance. */
void GoogVolumeSetting_SetConfig_Params_init(
    GoogVolumeSetting_SetConfig_Params* self,
    GoogVolumeSetting_SetConfig_Params_OnChange on_change,
    void* on_change_data);

/** De-initializes the given GoogVolumeSetting_SetConfig_Params instance. */
void GoogVolumeSetting_SetConfig_Params_deinit(
    GoogVolumeSetting_SetConfig_Params* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVolumeSetting_SetConfig_Params_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVolumeSetting_SetConfig_Params_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVolumeSetting_SetConfig_Params_to_json(
    const GoogVolumeSetting_SetConfig_Params* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVolumeSetting_SetConfig_Params_update_from_json(
    GoogVolumeSetting_SetConfig_Params* self,
    const IotaConstBuffer* json);

// The GoogVolumeSetting_SetConfig_Params_Data and
// GoogVolumeSetting_SetConfig_Params structs should only be accessed through
// the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  int32_t volume;
  bool muted;

  // The following fields should never be directly accessed.
  unsigned int has_volume : 1;
  unsigned int has_muted : 1;
} GoogVolumeSetting_SetConfig_Params_Data;

struct GoogVolumeSetting_SetConfig_Params_ {
  GoogVolumeSetting_SetConfig_Params_Data data_;
  GoogVolumeSetting_SetConfig_Params_OnChange on_change_;
  void* on_change_data_;

  void (*set_volume_)(GoogVolumeSetting_SetConfig_Params* self,
                      const int32_t value);

  void (*del_volume_)(GoogVolumeSetting_SetConfig_Params* self);

  void (*set_muted_)(GoogVolumeSetting_SetConfig_Params* self,
                     const bool value);

  void (*del_muted_)(GoogVolumeSetting_SetConfig_Params* self);
};

typedef struct GoogVolumeSetting_SetConfig_Results_
    GoogVolumeSetting_SetConfig_Results;

typedef void (*GoogVolumeSetting_SetConfig_Results_OnChange)(
    GoogVolumeSetting_SetConfig_Results* self,
    void* data);

/** Allocate and initialize a new GoogVolumeSetting_SetConfig_Results instance.
 */
GoogVolumeSetting_SetConfig_Results* GoogVolumeSetting_SetConfig_Results_create(
    GoogVolumeSetting_SetConfig_Results_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVolumeSetting_SetConfig_Results
 * instance. */
void GoogVolumeSetting_SetConfig_Results_destroy(
    GoogVolumeSetting_SetConfig_Results* self);

/** Initializes the given GoogVolumeSetting_SetConfig_Results instance. */
void GoogVolumeSetting_SetConfig_Results_init(
    GoogVolumeSetting_SetConfig_Results* self,
    GoogVolumeSetting_SetConfig_Results_OnChange on_change,
    void* on_change_data);

/** De-initializes the given GoogVolumeSetting_SetConfig_Results instance. */
void GoogVolumeSetting_SetConfig_Results_deinit(
    GoogVolumeSetting_SetConfig_Results* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVolumeSetting_SetConfig_Results_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVolumeSetting_SetConfig_Results_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVolumeSetting_SetConfig_Results_to_json(
    const GoogVolumeSetting_SetConfig_Results* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVolumeSetting_SetConfig_Results_update_from_json(
    GoogVolumeSetting_SetConfig_Results* self,
    const IotaConstBuffer* json);

// The GoogVolumeSetting_SetConfig_Results_Data and
// GoogVolumeSetting_SetConfig_Results structs should only be accessed through
// the macros defined in include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} GoogVolumeSetting_SetConfig_Results_Data;

struct GoogVolumeSetting_SetConfig_Results_ {
  GoogVolumeSetting_SetConfig_Results_Data data_;
  GoogVolumeSetting_SetConfig_Results_OnChange on_change_;
  void* on_change_data_;
};

typedef struct GoogVolumeSetting_State_ GoogVolumeSetting_State;

typedef void (*GoogVolumeSetting_State_OnChange)(GoogVolumeSetting_State* self,
                                                 void* data);

/** Allocate and initialize a new GoogVolumeSetting_State instance. */
GoogVolumeSetting_State* GoogVolumeSetting_State_create(
    GoogVolumeSetting_State_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVolumeSetting_State instance. */
void GoogVolumeSetting_State_destroy(GoogVolumeSetting_State* self);

/** Initializes the given GoogVolumeSetting_State instance. */
void GoogVolumeSetting_State_init(GoogVolumeSetting_State* self,
                                  GoogVolumeSetting_State_OnChange on_change,
                                  void* on_change_data);

/** De-initializes the given GoogVolumeSetting_State instance. */
void GoogVolumeSetting_State_deinit(GoogVolumeSetting_State* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVolumeSetting_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVolumeSetting_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVolumeSetting_State_to_json(const GoogVolumeSetting_State* self,
                                           IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVolumeSetting_State_update_from_json(
    GoogVolumeSetting_State* self,
    const IotaConstBuffer* json);

// The GoogVolumeSetting_State_Data and GoogVolumeSetting_State structs should
// only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  int32_t volume;
  bool muted;

  // The following fields should never be directly accessed.
  unsigned int has_volume : 1;
  unsigned int has_muted : 1;
} GoogVolumeSetting_State_Data;

struct GoogVolumeSetting_State_ {
  GoogVolumeSetting_State_Data data_;
  GoogVolumeSetting_State_OnChange on_change_;
  void* on_change_data_;

  void (*set_volume_)(GoogVolumeSetting_State* self, const int32_t value);

  void (*del_volume_)(GoogVolumeSetting_State* self);

  void (*set_muted_)(GoogVolumeSetting_State* self, const bool value);

  void (*del_muted_)(GoogVolumeSetting_State* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_VOLUME_SETTING_MAPS_H_
