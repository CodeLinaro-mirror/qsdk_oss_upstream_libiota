/*
 * Copyright 2017 Google Inc.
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

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/schema/traits/goog_video_inputs_enums.h"
#include "iota/schema/traits/goog_video_inputs_maps.h"

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/schema/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

static const uint32_t kGoogVideoInputs_Id = 0x00010012;
static const char kGoogVideoInputs_Name[] = "videoInputs";

// Forward declaration of main trait struct.
typedef struct GoogVideoInputs_ GoogVideoInputs;

typedef GoogVideoInputs_Errors GoogVideoInputs_SetConfig_Errors;

typedef struct {
  GoogVideoInputs_SetConfig_Errors code;
} GoogVideoInputs_SetConfig_Error;

/** Definition for either an error or result response on setconfig. */
typedef union {
  GoogVideoInputs_SetConfig_Error error;
  GoogVideoInputs_SetConfig_Results result;
} GoogVideoInputs_SetConfig_Response;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogVideoInputs_SetConfig_Handler)(
    GoogVideoInputs* self,
    GoogVideoInputs_SetConfig_Params* params,
    GoogVideoInputs_SetConfig_Response* response,
    void* user_data);

/** Command handlers for the GoogVideoInputs trait. */
typedef struct {
  GoogVideoInputs_SetConfig_Handler set_config;
} GoogVideoInputs_Handlers;

/** Allocate and initialize a new GoogVideoInputs trait. */
GoogVideoInputs* GoogVideoInputs_create(const char* name);

/**
 * Copies the callback handlers to this trait.
 */
void GoogVideoInputs_set_callbacks(GoogVideoInputs* self,
                                   void* user_data,
                                   GoogVideoInputs_Handlers handlers);

/** Teardown and deallocate a GoogVideoInputs trait. */
void GoogVideoInputs_destroy(GoogVideoInputs* self);

/** Dispatch a command targeted at this GoogVideoInputs trait. */
IotaStatus GoogVideoInputs_dispatch(GoogVideoInputs* self,
                                    IotaTraitCommandContext* command_context,
                                    IotaTraitDispatchResponse* response);

GoogVideoInputs_State* GoogVideoInputs_get_state(GoogVideoInputs* self);

/** JSON Schema descriptor for the GoogVideoInputs trait. */
extern const char kGoogVideoInputs_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_H_
