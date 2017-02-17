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
// SOURCE: gwv/goog/traits/volume_setting.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_VOLUME_SETTING_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_VOLUME_SETTING_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/schema/traits/goog_volume_setting_enums.h"
#include "iota/schema/traits/goog_volume_setting_maps.h"

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/schema/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

static const uint32_t kGoogVolumeSetting_Id = 0x00010011;
static const char kGoogVolumeSetting_Name[] = "volumeSetting";

// Forward declaration of main trait struct.
typedef struct GoogVolumeSetting_ GoogVolumeSetting;

typedef GoogVolumeSetting_Errors GoogVolumeSetting_SetConfig_Errors;

typedef struct {
  GoogVolumeSetting_SetConfig_Errors code;
} GoogVolumeSetting_SetConfig_Error;

/** Definition for either an error or result response on setconfig. */
typedef union {
  GoogVolumeSetting_SetConfig_Error error;
  GoogVolumeSetting_SetConfig_Results result;
} GoogVolumeSetting_SetConfig_Response;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogVolumeSetting_SetConfig_Handler)(
    GoogVolumeSetting* self,
    GoogVolumeSetting_SetConfig_Params* params,
    GoogVolumeSetting_SetConfig_Response* response,
    void* user_data);

/** Command handlers for the GoogVolumeSetting trait. */
typedef struct {
  GoogVolumeSetting_SetConfig_Handler set_config;
} GoogVolumeSetting_Handlers;

/** Allocate and initialize a new GoogVolumeSetting trait. */
GoogVolumeSetting* GoogVolumeSetting_create(const char* name);

/**
 * Copies the callback handlers to this trait.
 */
void GoogVolumeSetting_set_callbacks(GoogVolumeSetting* self,
                                     void* user_data,
                                     GoogVolumeSetting_Handlers handlers);

/** Teardown and deallocate a GoogVolumeSetting trait. */
void GoogVolumeSetting_destroy(GoogVolumeSetting* self);

/** Dispatch a command targeted at this GoogVolumeSetting trait. */
IotaStatus GoogVolumeSetting_dispatch(GoogVolumeSetting* self,
                                      IotaTraitCommandContext* command_context,
                                      IotaTraitDispatchResponse* response);

GoogVolumeSetting_State* GoogVolumeSetting_get_state(GoogVolumeSetting* self);

/** JSON Schema descriptor for the GoogVolumeSetting trait. */
extern const char kGoogVolumeSetting_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_VOLUME_SETTING_H_
