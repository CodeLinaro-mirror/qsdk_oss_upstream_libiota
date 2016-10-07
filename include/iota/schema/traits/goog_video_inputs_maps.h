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
// SOURCE: gwv/goog/traits/video_inputs.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_MAPS_H_

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/schema/traits/goog_video_inputs_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogVideoInputs_InputConfig_Array_
    GoogVideoInputs_InputConfig_Array;

typedef void (*GoogVideoInputs_InputConfig_Array_OnChange)(
    GoogVideoInputs_InputConfig_Array* self,
    void* data);

typedef struct GoogVideoInputs_InputConfig_ GoogVideoInputs_InputConfig;

typedef void (*GoogVideoInputs_InputConfig_OnChange)(
    GoogVideoInputs_InputConfig* self,
    void* data);

/** Allocate and initialize a new GoogVideoInputs_InputConfig instance. */
GoogVideoInputs_InputConfig* GoogVideoInputs_InputConfig_create(
    GoogVideoInputs_InputConfig_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVideoInputs_InputConfig instance.
 */
void GoogVideoInputs_InputConfig_destroy(GoogVideoInputs_InputConfig* self);

/** Initializes the given GoogVideoInputs_InputConfig instance. */
void GoogVideoInputs_InputConfig_init(
    GoogVideoInputs_InputConfig* self,
    GoogVideoInputs_InputConfig_OnChange on_change,
    void* on_change_data);

/** De-initializes the given GoogVideoInputs_InputConfig instance. */
void GoogVideoInputs_InputConfig_deinit(GoogVideoInputs_InputConfig* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVideoInputs_InputConfig_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVideoInputs_InputConfig_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVideoInputs_InputConfig_to_json(
    const GoogVideoInputs_InputConfig* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVideoInputs_InputConfig_update_from_json(
    GoogVideoInputs_InputConfig* self,
    const IotaConstBuffer* json);

#ifndef GoogVideoInputs_InputConfig_SIZEOF_LABEL
#define GoogVideoInputs_InputConfig_SIZEOF_LABEL 256
#endif

// The GoogVideoInputs_InputConfig_Data and GoogVideoInputs_InputConfig structs
// should only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  uint32_t array_index;
  char label[GoogVideoInputs_InputConfig_SIZEOF_LABEL];

  // The following fields should never be directly accessed.
  unsigned int has_array_index : 1;
  unsigned int has_label : 1;
} GoogVideoInputs_InputConfig_Data;

struct GoogVideoInputs_InputConfig_ {
  GoogVideoInputs_InputConfig_Data data_;
  GoogVideoInputs_InputConfig_OnChange on_change_;
  void* on_change_data_;

  void (*set_array_index_)(GoogVideoInputs_InputConfig* self,
                           const uint32_t value);

  void (*del_array_index_)(GoogVideoInputs_InputConfig* self);

  size_t (*set_label_)(GoogVideoInputs_InputConfig* self, const char* value);

  void (*del_label_)(GoogVideoInputs_InputConfig* self);
};

struct GoogVideoInputs_InputConfig_Array_ {
  GoogVideoInputs_InputConfig** items;
  uint32_t count;
  GoogVideoInputs_InputConfig_Array_OnChange on_change_;
  void* on_change_data_;
};

void GoogVideoInputs_InputConfig_Array_init(
    GoogVideoInputs_InputConfig_Array* self,
    GoogVideoInputs_InputConfig_Array_OnChange on_change,
    void* on_change_data);

IotaStatus GoogVideoInputs_InputConfig_Array_resize(
    GoogVideoInputs_InputConfig_Array* self,
    uint32_t count);

typedef struct GoogVideoInputs_InputState_Array_
    GoogVideoInputs_InputState_Array;

typedef void (*GoogVideoInputs_InputState_Array_OnChange)(
    GoogVideoInputs_InputState_Array* self,
    void* data);

typedef struct GoogVideoInputs_InputState_ GoogVideoInputs_InputState;

typedef void (*GoogVideoInputs_InputState_OnChange)(
    GoogVideoInputs_InputState* self,
    void* data);

/** Allocate and initialize a new GoogVideoInputs_InputState instance. */
GoogVideoInputs_InputState* GoogVideoInputs_InputState_create(
    GoogVideoInputs_InputState_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVideoInputs_InputState instance.
 */
void GoogVideoInputs_InputState_destroy(GoogVideoInputs_InputState* self);

/** Initializes the given GoogVideoInputs_InputState instance. */
void GoogVideoInputs_InputState_init(
    GoogVideoInputs_InputState* self,
    GoogVideoInputs_InputState_OnChange on_change,
    void* on_change_data);

/** De-initializes the given GoogVideoInputs_InputState instance. */
void GoogVideoInputs_InputState_deinit(GoogVideoInputs_InputState* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVideoInputs_InputState_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVideoInputs_InputState_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVideoInputs_InputState_to_json(
    const GoogVideoInputs_InputState* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVideoInputs_InputState_update_from_json(
    GoogVideoInputs_InputState* self,
    const IotaConstBuffer* json);

#ifndef GoogVideoInputs_InputState_SIZEOF_LABEL
#define GoogVideoInputs_InputState_SIZEOF_LABEL 256
#endif

// The GoogVideoInputs_InputState_Data and GoogVideoInputs_InputState structs
// should only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 4 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  char label[GoogVideoInputs_InputState_SIZEOF_LABEL];
  bool supports_label_writes;
  GoogVideoInputs_InputType type;
  uint32_t type_index;

  // The following fields should never be directly accessed.
  unsigned int has_label : 1;
  unsigned int has_supports_label_writes : 1;
  unsigned int has_type : 1;
  unsigned int has_type_index : 1;
} GoogVideoInputs_InputState_Data;

struct GoogVideoInputs_InputState_ {
  GoogVideoInputs_InputState_Data data_;
  GoogVideoInputs_InputState_OnChange on_change_;
  void* on_change_data_;

  size_t (*set_label_)(GoogVideoInputs_InputState* self, const char* value);

  void (*del_label_)(GoogVideoInputs_InputState* self);

  void (*set_supports_label_writes_)(GoogVideoInputs_InputState* self,
                                     const bool value);

  void (*del_supports_label_writes_)(GoogVideoInputs_InputState* self);

  void (*set_type_)(GoogVideoInputs_InputState* self,
                    const GoogVideoInputs_InputType value);

  void (*del_type_)(GoogVideoInputs_InputState* self);

  void (*set_type_index_)(GoogVideoInputs_InputState* self,
                          const uint32_t value);

  void (*del_type_index_)(GoogVideoInputs_InputState* self);
};

struct GoogVideoInputs_InputState_Array_ {
  GoogVideoInputs_InputState** items;
  uint32_t count;
  GoogVideoInputs_InputState_Array_OnChange on_change_;
  void* on_change_data_;
};

void GoogVideoInputs_InputState_Array_init(
    GoogVideoInputs_InputState_Array* self,
    GoogVideoInputs_InputState_Array_OnChange on_change,
    void* on_change_data);

IotaStatus GoogVideoInputs_InputState_Array_resize(
    GoogVideoInputs_InputState_Array* self,
    uint32_t count);

typedef struct GoogVideoInputs_SetConfig_Params_
    GoogVideoInputs_SetConfig_Params;

typedef void (*GoogVideoInputs_SetConfig_Params_OnChange)(
    GoogVideoInputs_SetConfig_Params* self,
    void* data);

/** Allocate and initialize a new GoogVideoInputs_SetConfig_Params instance. */
GoogVideoInputs_SetConfig_Params* GoogVideoInputs_SetConfig_Params_create(
    GoogVideoInputs_SetConfig_Params_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVideoInputs_SetConfig_Params
 * instance. */
void GoogVideoInputs_SetConfig_Params_destroy(
    GoogVideoInputs_SetConfig_Params* self);

/** Initializes the given GoogVideoInputs_SetConfig_Params instance. */
void GoogVideoInputs_SetConfig_Params_init(
    GoogVideoInputs_SetConfig_Params* self,
    GoogVideoInputs_SetConfig_Params_OnChange on_change,
    void* on_change_data);

/** De-initializes the given GoogVideoInputs_SetConfig_Params instance. */
void GoogVideoInputs_SetConfig_Params_deinit(
    GoogVideoInputs_SetConfig_Params* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVideoInputs_SetConfig_Params_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVideoInputs_SetConfig_Params_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVideoInputs_SetConfig_Params_to_json(
    const GoogVideoInputs_SetConfig_Params* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVideoInputs_SetConfig_Params_update_from_json(
    GoogVideoInputs_SetConfig_Params* self,
    const IotaConstBuffer* json);

// The GoogVideoInputs_SetConfig_Params_Data and
// GoogVideoInputs_SetConfig_Params structs should only be accessed through the
// macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  uint32_t current_input;
  GoogVideoInputs_InputConfig_Array* input_list;

  // The following fields should never be directly accessed.
  GoogVideoInputs_InputConfig_Array store_input_list;
  unsigned int has_current_input : 1;
  unsigned int has_input_list : 1;
} GoogVideoInputs_SetConfig_Params_Data;

struct GoogVideoInputs_SetConfig_Params_ {
  GoogVideoInputs_SetConfig_Params_Data data_;
  GoogVideoInputs_SetConfig_Params_OnChange on_change_;
  void* on_change_data_;

  void (*set_current_input_)(GoogVideoInputs_SetConfig_Params* self,
                             const uint32_t value);

  void (*del_current_input_)(GoogVideoInputs_SetConfig_Params* self);

  void (*set_input_list_)(GoogVideoInputs_SetConfig_Params* self);

  void (*del_input_list_)(GoogVideoInputs_SetConfig_Params* self);
};

typedef struct GoogVideoInputs_SetConfig_Results_
    GoogVideoInputs_SetConfig_Results;

typedef void (*GoogVideoInputs_SetConfig_Results_OnChange)(
    GoogVideoInputs_SetConfig_Results* self,
    void* data);

/** Allocate and initialize a new GoogVideoInputs_SetConfig_Results instance. */
GoogVideoInputs_SetConfig_Results* GoogVideoInputs_SetConfig_Results_create(
    GoogVideoInputs_SetConfig_Results_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVideoInputs_SetConfig_Results
 * instance. */
void GoogVideoInputs_SetConfig_Results_destroy(
    GoogVideoInputs_SetConfig_Results* self);

/** Initializes the given GoogVideoInputs_SetConfig_Results instance. */
void GoogVideoInputs_SetConfig_Results_init(
    GoogVideoInputs_SetConfig_Results* self,
    GoogVideoInputs_SetConfig_Results_OnChange on_change,
    void* on_change_data);

/** De-initializes the given GoogVideoInputs_SetConfig_Results instance. */
void GoogVideoInputs_SetConfig_Results_deinit(
    GoogVideoInputs_SetConfig_Results* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVideoInputs_SetConfig_Results_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVideoInputs_SetConfig_Results_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVideoInputs_SetConfig_Results_to_json(
    const GoogVideoInputs_SetConfig_Results* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVideoInputs_SetConfig_Results_update_from_json(
    GoogVideoInputs_SetConfig_Results* self,
    const IotaConstBuffer* json);

// The GoogVideoInputs_SetConfig_Results_Data and
// GoogVideoInputs_SetConfig_Results structs should only be accessed through the
// macros defined in include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} GoogVideoInputs_SetConfig_Results_Data;

struct GoogVideoInputs_SetConfig_Results_ {
  GoogVideoInputs_SetConfig_Results_Data data_;
  GoogVideoInputs_SetConfig_Results_OnChange on_change_;
  void* on_change_data_;
};

typedef struct GoogVideoInputs_State_ GoogVideoInputs_State;

typedef void (*GoogVideoInputs_State_OnChange)(GoogVideoInputs_State* self,
                                               void* data);

/** Allocate and initialize a new GoogVideoInputs_State instance. */
GoogVideoInputs_State* GoogVideoInputs_State_create(
    GoogVideoInputs_State_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given GoogVideoInputs_State instance. */
void GoogVideoInputs_State_destroy(GoogVideoInputs_State* self);

/** Initializes the given GoogVideoInputs_State instance. */
void GoogVideoInputs_State_init(GoogVideoInputs_State* self,
                                GoogVideoInputs_State_OnChange on_change,
                                void* on_change_data);

/** De-initializes the given GoogVideoInputs_State instance. */
void GoogVideoInputs_State_deinit(GoogVideoInputs_State* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogVideoInputs_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogVideoInputs_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogVideoInputs_State_to_json(const GoogVideoInputs_State* self,
                                         IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogVideoInputs_State_update_from_json(GoogVideoInputs_State* self,
                                                  const IotaConstBuffer* json);

// The GoogVideoInputs_State_Data and GoogVideoInputs_State structs should only
// be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  uint32_t current_input;
  GoogVideoInputs_InputState_Array* input_list;

  // The following fields should never be directly accessed.
  GoogVideoInputs_InputState_Array store_input_list;
  unsigned int has_current_input : 1;
  unsigned int has_input_list : 1;
} GoogVideoInputs_State_Data;

struct GoogVideoInputs_State_ {
  GoogVideoInputs_State_Data data_;
  GoogVideoInputs_State_OnChange on_change_;
  void* on_change_data_;

  void (*set_current_input_)(GoogVideoInputs_State* self, const uint32_t value);

  void (*del_current_input_)(GoogVideoInputs_State* self);

  void (*set_input_list_)(GoogVideoInputs_State* self);

  void (*del_input_list_)(GoogVideoInputs_State* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_MAPS_H_
