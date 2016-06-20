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
// SOURCE: gwv/goog/component/color_xy.proto

#ifndef GOOG_COLOR_XY_H_
#define GOOG_COLOR_XY_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "src/trait/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

// Forward declaration of main trait struct.
typedef struct GoogColorXY_ GoogColorXY;

typedef enum {
  GoogColorXY_ERROR_UNKNOWN = 0,
  GoogColorXY_ERROR_COLOR_OUT_OF_RANGE = 1,
} GoogColorXY_Errors;

/** ColorCoordinate object for the GoogColorXY trait. */
typedef struct {
  float colorY;
  float colorX;
} GoogColorXY_ColorCoordinate;

/** State data for the GoogColorXY trait. */
typedef struct {
  GoogColorXY_ColorCoordinate color_cap_red;
  GoogColorXY_ColorCoordinate color_cap_green;
  GoogColorXY_ColorCoordinate color_cap_blue;
  GoogColorXY_ColorCoordinate color_setting;
} GoogColorXY_State;

/** Parameters struct for the SetConfig command. */
typedef struct {
  GoogColorXY_ColorCoordinate color_setting;
} GoogColorXY_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogColorXY_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogColorXY_SetConfig_Handler)(
    GoogColorXY* self,
    GoogColorXY_SetConfig_Params* params,
    GoogColorXY_SetConfig_Results* result,
    GoogColorXY_Errors* errors,
    void* user_data);

/** Command handlers for the GoogColorXY trait. */
typedef struct {
  GoogColorXY_SetConfig_Handler set_config;
} GoogColorXY_Handlers;

/** Nested traits for the GoogColorXY trait. */
typedef struct { char _empty; } GoogColorXY_Subtraits;

/** Allocate and initialize a new GoogColorXY trait. */
GoogColorXY* GoogColorXY_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogColorXY_set_callbacks(GoogColorXY* self,
                               GoogColorXY_Handlers handlers);

/** Teardown and deallocate a GoogColorXY trait. */
void GoogColorXY_destroy(GoogColorXY* self);

/** Dispatch a command targeted at this GoogColorXY trait. */
IotaStatus GoogColorXY_dispatch(GoogColorXY* self,
                                IotaTraitCommandContext* command_context,
                                IotaBuffer* result);

/** Set the current state of this GoogColorXY trait. */
void GoogColorXY_set_state(GoogColorXY* self, const GoogColorXY_State* state);

/**
 * Copies the current state of this GoogColorXY trait into the
 * given pointer.
 */
void GoogColorXY_get_state(GoogColorXY* self, GoogColorXY_State* state);

/** JSON Schema descriptor for the GoogColorXY trait. */
extern const char kGoogColorXY_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // GOOG_COLOR_XY_H_
