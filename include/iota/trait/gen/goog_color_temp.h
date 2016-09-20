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
// SOURCE: gwv/goog/traits/color_temp.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_COLOR_TEMP_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_COLOR_TEMP_H_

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

static const uint32_t kGoogColorTemp_Id = 0x00010009;
static const char kGoogColorTemp_Name[] = "colorTemp";

// Forward declaration of main trait struct.
typedef struct GoogColorTemp_ GoogColorTemp;

typedef enum {
  GoogColorTemp_ERROR_UNKNOWN = 0,
  GoogColorTemp_ERROR_UNEXPECTED_ERROR = 1,
  GoogColorTemp_ERROR_VALUE_OUT_OF_RANGE = 2,
} GoogColorTemp_Errors;

/** State data for the GoogColorTemp trait. */
typedef struct {
  int32_t color_temp;
  int32_t min_color_temp;
  int32_t max_color_temp;
} GoogColorTemp_State;

/** Parameters struct for the SetConfig command. */
typedef struct { int32_t color_temp; } GoogColorTemp_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogColorTemp_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogColorTemp_SetConfig_Handler)(
    GoogColorTemp* self,
    GoogColorTemp_SetConfig_Params* params,
    GoogColorTemp_SetConfig_Results* result,
    GoogColorTemp_Errors* errors,
    void* user_data);

/** Command handlers for the GoogColorTemp trait. */
typedef struct {
  GoogColorTemp_SetConfig_Handler set_config;
} GoogColorTemp_Handlers;

/** Allocate and initialize a new GoogColorTemp trait. */
GoogColorTemp* GoogColorTemp_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogColorTemp_set_callbacks(GoogColorTemp* self,
                                 GoogColorTemp_Handlers handlers);

/** Teardown and deallocate a GoogColorTemp trait. */
void GoogColorTemp_destroy(GoogColorTemp* self);

/** Dispatch a command targeted at this GoogColorTemp trait. */
IotaStatus GoogColorTemp_dispatch(GoogColorTemp* self,
                                  IotaTraitCommandContext* command_context,
                                  IotaBuffer* result);

/** Set the current state of this GoogColorTemp trait. */
void GoogColorTemp_set_state(GoogColorTemp* self,
                             const GoogColorTemp_State* state);

/**
 * Copies the current state of this GoogColorTemp trait into the
 * given pointer.
 */
void GoogColorTemp_get_state(GoogColorTemp* self, GoogColorTemp_State* state);

/** JSON Schema descriptor for the GoogColorTemp trait. */
extern const char kGoogColorTemp_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_COLOR_TEMP_H_
