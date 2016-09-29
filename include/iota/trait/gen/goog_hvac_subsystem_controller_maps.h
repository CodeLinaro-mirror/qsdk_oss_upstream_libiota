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
// SOURCE: gwv/goog/traits/hvac_subsystem_controller.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_HVAC_SUBSYSTEM_CONTROLLER_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_HVAC_SUBSYSTEM_CONTROLLER_MAPS_H_

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/iota/trait/gen/goog_hvac_subsystem_controller_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GoogHvacSubsystemController_SetConfig_Params_Map_
    GoogHvacSubsystemController_SetConfig_Params_Map;

typedef void (*GoogHvacSubsystemController_SetConfig_Params_Map_OnChange)(
    GoogHvacSubsystemController_SetConfig_Params_Map* self,
    void* data);

/** Initializes the given GoogHvacSubsystemController_SetConfig_Params instance.
 */
void GoogHvacSubsystemController_SetConfig_Params_Map_init(
    GoogHvacSubsystemController_SetConfig_Params_Map* self,
    GoogHvacSubsystemController_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogHvacSubsystemController_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus
GoogHvacSubsystemController_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogHvacSubsystemController_SetConfig_Params_Map_to_json(
    GoogHvacSubsystemController_SetConfig_Params_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogHvacSubsystemController_SetConfig_Params_Map_update_from_json(
    GoogHvacSubsystemController_SetConfig_Params_Map* self,
    const IotaConstBuffer* json);

// The GoogHvacSubsystemController_SetConfig_Params_Data and
// GoogHvacSubsystemController_SetConfig_Params_Map structs should only be
// accessed through the macros defined in include/iota/map.h.

typedef struct {
  // This field should be accessed via IOTA_MAP_HAS, IOTA_MAP_GET,
  // IOTA_MAP_SET, and IOTA_MAP_DEL.
  GoogHvacSubsystemController_ControllerMode controller_mode;

  // This field should never be directly accessed.
  unsigned int has_controller_mode : 1;
} GoogHvacSubsystemController_SetConfig_Params_Data;

struct GoogHvacSubsystemController_SetConfig_Params_Map_ {
  GoogHvacSubsystemController_SetConfig_Params_Data data_;
  GoogHvacSubsystemController_SetConfig_Params_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_controller_mode_)(
      GoogHvacSubsystemController_SetConfig_Params_Map* self,
      const GoogHvacSubsystemController_ControllerMode value);

  void (*del_controller_mode_)(
      GoogHvacSubsystemController_SetConfig_Params_Map* self);
};

typedef struct GoogHvacSubsystemController_SetConfig_Results_Map_
    GoogHvacSubsystemController_SetConfig_Results_Map;

typedef void (*GoogHvacSubsystemController_SetConfig_Results_Map_OnChange)(
    GoogHvacSubsystemController_SetConfig_Results_Map* self,
    void* data);

/** Initializes the given GoogHvacSubsystemController_SetConfig_Results
 * instance. */
void GoogHvacSubsystemController_SetConfig_Results_Map_init(
    GoogHvacSubsystemController_SetConfig_Results_Map* self,
    GoogHvacSubsystemController_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogHvacSubsystemController_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus
GoogHvacSubsystemController_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogHvacSubsystemController_SetConfig_Results_Map_to_json(
    GoogHvacSubsystemController_SetConfig_Results_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogHvacSubsystemController_SetConfig_Results_Map_update_from_json(
    GoogHvacSubsystemController_SetConfig_Results_Map* self,
    const IotaConstBuffer* json);

// The GoogHvacSubsystemController_SetConfig_Results_Data and
// GoogHvacSubsystemController_SetConfig_Results_Map structs should only be
// accessed through the macros defined in include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} GoogHvacSubsystemController_SetConfig_Results_Data;

struct GoogHvacSubsystemController_SetConfig_Results_Map_ {
  GoogHvacSubsystemController_SetConfig_Results_Data data_;
  GoogHvacSubsystemController_SetConfig_Results_Map_OnChange on_change_;
  void* on_change_data_;
};

typedef struct GoogHvacSubsystemController_State_Map_
    GoogHvacSubsystemController_State_Map;

typedef void (*GoogHvacSubsystemController_State_Map_OnChange)(
    GoogHvacSubsystemController_State_Map* self,
    void* data);

/** Initializes the given GoogHvacSubsystemController_State instance. */
void GoogHvacSubsystemController_State_Map_init(
    GoogHvacSubsystemController_State_Map* self,
    GoogHvacSubsystemController_State_Map_OnChange on_change,
    void* on_change_data);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool GoogHvacSubsystemController_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus GoogHvacSubsystemController_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus GoogHvacSubsystemController_State_Map_to_json(
    GoogHvacSubsystemController_State_Map* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus GoogHvacSubsystemController_State_Map_update_from_json(
    GoogHvacSubsystemController_State_Map* self,
    const IotaConstBuffer* json);

// The GoogHvacSubsystemController_State_Data and
// GoogHvacSubsystemController_State_Map structs should only be accessed through
// the macros defined in include/iota/map.h.

typedef struct {
  // These 5 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  GoogHvacSubsystemController_ControllerMode controller_mode;
  GoogHvacSubsystemController_SubsystemState subsystem_state;
  bool supports_mode_disabled;
  bool supports_mode_always_on;
  bool supports_mode_auto;

  // The following fields should never be directly accessed.
  unsigned int has_controller_mode : 1;
  unsigned int has_subsystem_state : 1;
  unsigned int has_supports_mode_disabled : 1;
  unsigned int has_supports_mode_always_on : 1;
  unsigned int has_supports_mode_auto : 1;
} GoogHvacSubsystemController_State_Data;

struct GoogHvacSubsystemController_State_Map_ {
  GoogHvacSubsystemController_State_Data data_;
  GoogHvacSubsystemController_State_Map_OnChange on_change_;
  void* on_change_data_;

  void (*set_controller_mode_)(
      GoogHvacSubsystemController_State_Map* self,
      const GoogHvacSubsystemController_ControllerMode value);

  void (*del_controller_mode_)(GoogHvacSubsystemController_State_Map* self);

  void (*set_subsystem_state_)(
      GoogHvacSubsystemController_State_Map* self,
      const GoogHvacSubsystemController_SubsystemState value);

  void (*del_subsystem_state_)(GoogHvacSubsystemController_State_Map* self);

  void (*set_supports_mode_disabled_)(
      GoogHvacSubsystemController_State_Map* self,
      const bool value);

  void (*del_supports_mode_disabled_)(
      GoogHvacSubsystemController_State_Map* self);

  void (*set_supports_mode_always_on_)(
      GoogHvacSubsystemController_State_Map* self,
      const bool value);

  void (*del_supports_mode_always_on_)(
      GoogHvacSubsystemController_State_Map* self);

  void (*set_supports_mode_auto_)(GoogHvacSubsystemController_State_Map* self,
                                  const bool value);

  void (*del_supports_mode_auto_)(GoogHvacSubsystemController_State_Map* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_HVAC_SUBSYSTEM_CONTROLLER_MAPS_H_
