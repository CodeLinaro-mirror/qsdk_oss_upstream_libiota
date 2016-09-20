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
// SOURCE: gwv/goog/traits/color_xy.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_COLOR_XY_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_COLOR_XY_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/trait/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

static const uint32_t kGoogColorXy_Id = 0x00010007;
static const char kGoogColorXy_Name[] = "colorXy";

// Forward declaration of main trait struct.
typedef struct GoogColorXy_ GoogColorXy;

typedef enum {
  GoogColorXy_ERROR_UNKNOWN = 0,
  GoogColorXy_ERROR_UNEXPECTED_ERROR = 1,
  GoogColorXy_ERROR_VALUE_OUT_OF_RANGE = 2,
} GoogColorXy_Errors;

/** ColorCoordinate struct for the GoogColorXy trait. */
typedef struct {
  float color_y;
  float color_x;
} GoogColorXy_ColorCoordinate;

/** State data for the GoogColorXy trait. */
typedef struct {
  GoogColorXy_ColorCoordinate color_cap_red;
  GoogColorXy_ColorCoordinate color_cap_green;
  GoogColorXy_ColorCoordinate color_cap_blue;
  GoogColorXy_ColorCoordinate color_setting;
} GoogColorXy_State;

/** Parameters struct for the SetConfig command. */
typedef struct {
  GoogColorXy_ColorCoordinate color_setting;
} GoogColorXy_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogColorXy_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogColorXy_SetConfig_Handler)(
    GoogColorXy* self,
    GoogColorXy_SetConfig_Params* params,
    GoogColorXy_SetConfig_Results* result,
    GoogColorXy_Errors* errors,
    void* user_data);

/** Command handlers for the GoogColorXy trait. */
typedef struct {
  GoogColorXy_SetConfig_Handler set_config;
} GoogColorXy_Handlers;

/** Allocate and initialize a new GoogColorXy trait. */
GoogColorXy* GoogColorXy_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogColorXy_set_callbacks(GoogColorXy* self,
                               GoogColorXy_Handlers handlers);

/** Teardown and deallocate a GoogColorXy trait. */
void GoogColorXy_destroy(GoogColorXy* self);

/** Dispatch a command targeted at this GoogColorXy trait. */
IotaStatus GoogColorXy_dispatch(GoogColorXy* self,
                                IotaTraitCommandContext* command_context,
                                IotaBuffer* result);

/** Set the current state of this GoogColorXy trait. */
void GoogColorXy_set_state(GoogColorXy* self, const GoogColorXy_State* state);

/**
 * Copies the current state of this GoogColorXy trait into the
 * given pointer.
 */
void GoogColorXy_get_state(GoogColorXy* self, GoogColorXy_State* state);

/** JSON Schema descriptor for the GoogColorXy trait. */
extern const char kGoogColorXy_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_COLOR_XY_H_
