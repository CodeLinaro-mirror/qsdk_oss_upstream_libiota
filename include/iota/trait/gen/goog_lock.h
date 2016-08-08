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
// SOURCE: gwv/goog/component/lock.proto

#ifndef GOOG_LOCK_H_
#define GOOG_LOCK_H_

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
typedef struct GoogLock_ GoogLock;

typedef enum {
  GoogLock_LOCKED_STATE_UNKNOWN = 0,
  GoogLock_LOCKED_STATE_LOCKED = 1,
  GoogLock_LOCKED_STATE_UNLOCKED = 2,
  GoogLock_LOCKED_STATE_PARTIALLY_LOCKED = 3,
} GoogLock_LockedState;

typedef enum {
  GoogLock_ERROR_UNKNOWN = 0,
  GoogLock_ERROR_UNEXPECTED_ERROR = 1,
  GoogLock_ERROR_VALUE_OUT_OF_RANGE = 2,
  GoogLock_ERROR_INVALID_VALUE = 3,
  GoogLock_ERROR_JAMMED = 1001,
  GoogLock_ERROR_LOCKING_NOT_SUPPORTED = 1002,
} GoogLock_Errors;

/** State data for the GoogLock trait. */
typedef struct {
  GoogLock_LockedState locked_state;
  bool is_locking_supported;
} GoogLock_State;

/** Parameters struct for the SetConfig command. */
typedef struct { GoogLock_LockedState locked_state; } GoogLock_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogLock_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaTraitCallbackStatus (*GoogLock_SetConfig_Handler)(
    GoogLock* self,
    GoogLock_SetConfig_Params* params,
    GoogLock_SetConfig_Results* result,
    GoogLock_Errors* errors,
    void* user_data);

/** Command handlers for the GoogLock trait. */
typedef struct { GoogLock_SetConfig_Handler set_config; } GoogLock_Handlers;

/** Nested traits for the GoogLock trait. */
typedef struct { char _empty; } GoogLock_Subtraits;

/** Allocate and initialize a new GoogLock trait. */
GoogLock* GoogLock_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogLock_set_callbacks(GoogLock* self, GoogLock_Handlers handlers);

/** Teardown and deallocate a GoogLock trait. */
void GoogLock_destroy(GoogLock* self);

/** Dispatch a command targeted at this GoogLock trait. */
IotaStatus GoogLock_dispatch(GoogLock* self,
                             IotaTraitCommandContext* command_context,
                             IotaBuffer* result);

/** Set the current state of this GoogLock trait. */
void GoogLock_set_state(GoogLock* self, const GoogLock_State* state);

/**
 * Copies the current state of this GoogLock trait into the
 * given pointer.
 */
void GoogLock_get_state(GoogLock* self, GoogLock_State* state);

/** JSON Schema descriptor for the GoogLock trait. */
extern const char kGoogLock_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // GOOG_LOCK_H_
