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
// SOURCE: gwv/goog/traits/temp_units_setting.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_UNITS_SETTING_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_UNITS_SETTING_H_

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

static const uint32_t kGoogTempUnitsSetting_Id = 0x0001000c;
static const char kGoogTempUnitsSetting_Name[] = "tempUnitsSetting";

// Forward declaration of main trait struct.
typedef struct GoogTempUnitsSetting_ GoogTempUnitsSetting;

typedef enum {
  GoogTempUnitsSetting_ERROR_UNKNOWN = 0,
  GoogTempUnitsSetting_ERROR_UNEXPECTED_ERROR = 1,
  GoogTempUnitsSetting_ERROR_INVALID_VALUE = 3,
} GoogTempUnitsSetting_Errors;

typedef enum {
  GoogTempUnitsSetting_TEMPERATURE_UNITS_UNKNOWN = 0,
  GoogTempUnitsSetting_TEMPERATURE_UNITS_FAHRENHEIT = 1,
  GoogTempUnitsSetting_TEMPERATURE_UNITS_CELSIUS = 2,
} GoogTempUnitsSetting_TemperatureUnits;

/** State data for the GoogTempUnitsSetting trait. */
typedef struct {
  GoogTempUnitsSetting_TemperatureUnits units;
} GoogTempUnitsSetting_State;

/** Parameters struct for the SetConfig command. */
typedef struct {
  GoogTempUnitsSetting_TemperatureUnits units;
} GoogTempUnitsSetting_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogTempUnitsSetting_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogTempUnitsSetting_SetConfig_Handler)(
    GoogTempUnitsSetting* self,
    GoogTempUnitsSetting_SetConfig_Params* params,
    GoogTempUnitsSetting_SetConfig_Results* result,
    GoogTempUnitsSetting_Errors* errors,
    void* user_data);

/** Command handlers for the GoogTempUnitsSetting trait. */
typedef struct {
  GoogTempUnitsSetting_SetConfig_Handler set_config;
} GoogTempUnitsSetting_Handlers;

/** Allocate and initialize a new GoogTempUnitsSetting trait. */
GoogTempUnitsSetting* GoogTempUnitsSetting_create(const char* name,
                                                  void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogTempUnitsSetting_set_callbacks(GoogTempUnitsSetting* self,
                                        GoogTempUnitsSetting_Handlers handlers);

/** Teardown and deallocate a GoogTempUnitsSetting trait. */
void GoogTempUnitsSetting_destroy(GoogTempUnitsSetting* self);

/** Dispatch a command targeted at this GoogTempUnitsSetting trait. */
IotaStatus GoogTempUnitsSetting_dispatch(
    GoogTempUnitsSetting* self,
    IotaTraitCommandContext* command_context,
    IotaBuffer* result);

/** Set the current state of this GoogTempUnitsSetting trait. */
void GoogTempUnitsSetting_set_state(GoogTempUnitsSetting* self,
                                    const GoogTempUnitsSetting_State* state);

/**
 * Copies the current state of this GoogTempUnitsSetting trait into the
 * given pointer.
 */
void GoogTempUnitsSetting_get_state(GoogTempUnitsSetting* self,
                                    GoogTempUnitsSetting_State* state);

/** JSON Schema descriptor for the GoogTempUnitsSetting trait. */
extern const char kGoogTempUnitsSetting_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_TEMP_UNITS_SETTING_H_
