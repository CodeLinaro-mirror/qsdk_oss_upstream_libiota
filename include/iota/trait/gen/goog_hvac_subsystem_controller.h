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

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_HVAC_SUBSYSTEM_CONTROLLER_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_HVAC_SUBSYSTEM_CONTROLLER_H_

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

static const uint32_t kGoogHvacSubsystemController_Id = 0x0001000d;
static const char kGoogHvacSubsystemController_Name[] =
    "hvacSubsystemController";

// Forward declaration of main trait struct.
typedef struct GoogHvacSubsystemController_ GoogHvacSubsystemController;

typedef enum {
  GoogHvacSubsystemController_ERROR_UNKNOWN = 0,
  GoogHvacSubsystemController_ERROR_UNEXPECTED_ERROR = 1,
  GoogHvacSubsystemController_ERROR_INVALID_VALUE = 3,
  GoogHvacSubsystemController_ERROR_INVALID_STATE = 4,
} GoogHvacSubsystemController_Errors;

typedef enum {
  GoogHvacSubsystemController_CONTROLLER_MODE_UNKNOWN = 0,
  GoogHvacSubsystemController_CONTROLLER_MODE_DISABLED = 1,
  GoogHvacSubsystemController_CONTROLLER_MODE_ALWAYS_ON = 2,
  GoogHvacSubsystemController_CONTROLLER_MODE_AUTO = 3,
} GoogHvacSubsystemController_ControllerMode;

typedef enum {
  GoogHvacSubsystemController_SUBSYSTEM_STATE_UNKNOWN = 0,
  GoogHvacSubsystemController_SUBSYSTEM_STATE_OFF = 1,
  GoogHvacSubsystemController_SUBSYSTEM_STATE_ON = 2,
} GoogHvacSubsystemController_SubsystemState;

/** State data for the GoogHvacSubsystemController trait. */
typedef struct {
  GoogHvacSubsystemController_ControllerMode controller_mode;
  GoogHvacSubsystemController_SubsystemState subsystem_state;
  bool supports_mode_disabled;
  bool supports_mode_always_on;
  bool supports_mode_auto;
} GoogHvacSubsystemController_State;

/** Parameters struct for the SetConfig command. */
typedef struct {
  GoogHvacSubsystemController_ControllerMode controller_mode;
} GoogHvacSubsystemController_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogHvacSubsystemController_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (
    *GoogHvacSubsystemController_SetConfig_Handler)(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_SetConfig_Params* params,
    GoogHvacSubsystemController_SetConfig_Results* result,
    GoogHvacSubsystemController_Errors* errors,
    void* user_data);

/** Command handlers for the GoogHvacSubsystemController trait. */
typedef struct {
  GoogHvacSubsystemController_SetConfig_Handler set_config;
} GoogHvacSubsystemController_Handlers;

/** Allocate and initialize a new GoogHvacSubsystemController trait. */
GoogHvacSubsystemController* GoogHvacSubsystemController_create(
    const char* name,
    void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogHvacSubsystemController_set_callbacks(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_Handlers handlers);

/** Teardown and deallocate a GoogHvacSubsystemController trait. */
void GoogHvacSubsystemController_destroy(GoogHvacSubsystemController* self);

/** Dispatch a command targeted at this GoogHvacSubsystemController trait. */
IotaStatus GoogHvacSubsystemController_dispatch(
    GoogHvacSubsystemController* self,
    IotaTraitCommandContext* command_context,
    IotaBuffer* result);

/** Set the current state of this GoogHvacSubsystemController trait. */
void GoogHvacSubsystemController_set_state(
    GoogHvacSubsystemController* self,
    const GoogHvacSubsystemController_State* state);

/**
 * Copies the current state of this GoogHvacSubsystemController trait into the
 * given pointer.
 */
void GoogHvacSubsystemController_get_state(
    GoogHvacSubsystemController* self,
    GoogHvacSubsystemController_State* state);

/** JSON Schema descriptor for the GoogHvacSubsystemController trait. */
extern const char kGoogHvacSubsystemController_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_HVAC_SUBSYSTEM_CONTROLLER_H_
