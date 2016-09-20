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

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_DEVICE_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_DEVICE_H_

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

static const uint32_t kGoogDevice_Id = 0x00010002;
static const char kGoogDevice_Name[] = "device";

// Forward declaration of main trait struct.
typedef struct GoogDevice_ GoogDevice;

typedef enum {
  GoogDevice_ERROR_UNKNOWN = 0,
  GoogDevice_ERROR_UNEXPECTED_ERROR = 1,
  GoogDevice_ERROR_VALUE_OUT_OF_RANGE = 2,
  GoogDevice_ERROR_INVALID_VALUE = 3,
} GoogDevice_Errors;

/** State data for the GoogDevice trait. */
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
typedef struct {
  char name[GoogDevice_State_SIZEOF_NAME];
  char location[GoogDevice_State_SIZEOF_LOCATION];
  char description[GoogDevice_State_SIZEOF_DESCRIPTION];
  char serial_number[GoogDevice_State_SIZEOF_SERIAL_NUMBER];
  char hardware_id[GoogDevice_State_SIZEOF_HARDWARE_ID];
  char firmware_version[GoogDevice_State_SIZEOF_FIRMWARE_VERSION];
} GoogDevice_State;

/** Parameters struct for the SetConfig command. */
#ifndef GoogDevice_SetConfig_Params_SIZEOF_NAME
#define GoogDevice_SetConfig_Params_SIZEOF_NAME 256
#endif
#ifndef GoogDevice_SetConfig_Params_SIZEOF_LOCATION
#define GoogDevice_SetConfig_Params_SIZEOF_LOCATION 256
#endif
#ifndef GoogDevice_SetConfig_Params_SIZEOF_DESCRIPTION
#define GoogDevice_SetConfig_Params_SIZEOF_DESCRIPTION 256
#endif
typedef struct {
  char name[GoogDevice_SetConfig_Params_SIZEOF_NAME];
  char location[GoogDevice_SetConfig_Params_SIZEOF_LOCATION];
  char description[GoogDevice_SetConfig_Params_SIZEOF_DESCRIPTION];
} GoogDevice_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogDevice_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogDevice_SetConfig_Handler)(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* errors,
    void* user_data);

/** Command handlers for the GoogDevice trait. */
typedef struct { GoogDevice_SetConfig_Handler set_config; } GoogDevice_Handlers;

/** Allocate and initialize a new GoogDevice trait. */
GoogDevice* GoogDevice_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogDevice_set_callbacks(GoogDevice* self, GoogDevice_Handlers handlers);

/** Teardown and deallocate a GoogDevice trait. */
void GoogDevice_destroy(GoogDevice* self);

/** Dispatch a command targeted at this GoogDevice trait. */
IotaStatus GoogDevice_dispatch(GoogDevice* self,
                               IotaTraitCommandContext* command_context,
                               IotaBuffer* result);

/** Set the current state of this GoogDevice trait. */
void GoogDevice_set_state(GoogDevice* self, const GoogDevice_State* state);

/**
 * Copies the current state of this GoogDevice trait into the
 * given pointer.
 */
void GoogDevice_get_state(GoogDevice* self, GoogDevice_State* state);

/** JSON Schema descriptor for the GoogDevice trait. */
extern const char kGoogDevice_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_DEVICE_H_
