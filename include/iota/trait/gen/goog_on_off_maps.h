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
// SOURCE: gwv/goog/traits/on_off.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_ON_OFF_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_ON_OFF_MAPS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/trait/gen/goog_on_off_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogOnOff_SetConfig_Params_Map_ GoogOnOff_SetConfig_Params_Map;

typedef void (*GoogOnOff_SetConfig_Params_Map_OnChange)(
    GoogOnOff_SetConfig_Params_Map* self,
    void* data);

/** Initializes the given GoogOnOff_SetConfig_Params instance. */
void GoogOnOff_SetConfig_Params_Map_init(
    GoogOnOff_SetConfig_Params_Map* self,
    GoogOnOff_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogOnOff_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/** Decode tokenized JSON into this map. */
IotaStatus GoogOnOff_SetConfig_Params_json_decode(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogOnOff_SetConfig_Params_Map* self);

// The GoogOnOff_SetConfig_Params_Data and GoogOnOff_SetConfig_Params_Map
// structs should only be accessed through the macros defined in
// include/iota/map.h.

typedef struct {
  // This field name can be passed to IOTA_MAP_HAS, IOTA_MAP_GET,
  // IOTA_MAP_SET, and IOTA_MAP_DEL.
  GoogOnOff_OnOffState state;
  unsigned int has_state : 1;
} GoogOnOff_SetConfig_Params_Data;

struct GoogOnOff_SetConfig_Params_Map_ {
  GoogOnOff_SetConfig_Params_Data data_;
  GoogOnOff_SetConfig_Params_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_state_)(GoogOnOff_SetConfig_Params_Map* self,
                     const GoogOnOff_OnOffState value);

  void (*del_state_)(GoogOnOff_SetConfig_Params_Map* self);
};

typedef struct GoogOnOff_SetConfig_Results_Map_ GoogOnOff_SetConfig_Results_Map;

typedef void (*GoogOnOff_SetConfig_Results_Map_OnChange)(
    GoogOnOff_SetConfig_Results_Map* self,
    void* data);

/** Initializes the given GoogOnOff_SetConfig_Results instance. */
void GoogOnOff_SetConfig_Results_Map_init(
    GoogOnOff_SetConfig_Results_Map* self,
    GoogOnOff_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogOnOff_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/** Decode tokenized JSON into this map. */
IotaStatus GoogOnOff_SetConfig_Results_json_decode(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogOnOff_SetConfig_Results_Map* self);

// The GoogOnOff_SetConfig_Results_Data and GoogOnOff_SetConfig_Results_Map
// structs should only be accessed through the macros defined in
// include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} GoogOnOff_SetConfig_Results_Data;

struct GoogOnOff_SetConfig_Results_Map_ {
  GoogOnOff_SetConfig_Results_Data data_;
  GoogOnOff_SetConfig_Results_Map_OnChange on_change_;
  void* on_change_data_;
};

typedef struct GoogOnOff_State_Map_ GoogOnOff_State_Map;

typedef void (*GoogOnOff_State_Map_OnChange)(GoogOnOff_State_Map* self,
                                             void* data);

/** Initializes the given GoogOnOff_State instance. */
void GoogOnOff_State_Map_init(GoogOnOff_State_Map* self,
                              GoogOnOff_State_Map_OnChange on_change,
                              void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogOnOff_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/** Decode tokenized JSON into this map. */
IotaStatus GoogOnOff_State_json_decode(const IotaJsonContext* json_context,
                                       size_t parent_token,
                                       GoogOnOff_State_Map* self);

// The GoogOnOff_State_Data and GoogOnOff_State_Map structs should only be
// accessed through the macros defined in include/iota/map.h.

typedef struct {
  // This field name can be passed to IOTA_MAP_HAS, IOTA_MAP_GET,
  // IOTA_MAP_SET, and IOTA_MAP_DEL.
  GoogOnOff_OnOffState state;
  unsigned int has_state : 1;
} GoogOnOff_State_Data;

struct GoogOnOff_State_Map_ {
  GoogOnOff_State_Data data_;
  GoogOnOff_State_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_state_)(GoogOnOff_State_Map* self,
                     const GoogOnOff_OnOffState value);

  void (*del_state_)(GoogOnOff_State_Map* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_ON_OFF_MAPS_H_
