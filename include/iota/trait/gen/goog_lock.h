// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 16:19:37.446041
// SOURCE: gwv/vendor/goog/traits/lock.proto

#ifndef GOOG_LOCK_H_
#define GOOG_LOCK_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "src/trait/trait.h"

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
  GoogLock_ERROR_JAMMED = 1,
  GoogLock_ERROR_LOCKING_NOT_SUPPORTED = 2,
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
} GoogLock_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef GoogLock_Errors (*GoogLock_SetConfig_Handler)(
    GoogLock* self,
    GoogLock_SetConfig_Params* params,
    GoogLock_SetConfig_Results* result);

typedef struct { GoogLock_SetConfig_Handler set_config; } GoogLock_Handlers;

/** Allocate and initialize a new GoogLock trait. */
GoogLock* GoogLock_create(const char* name);

/** Teardown and deallocate a GoogLock trait. */
void GoogLock_destroy(GoogLock* self);

/** Dispatch a command targeted at this GoogLock trait. */
void GoogLock_dispatch(GoogLock* self,
                       IotaTraitCommandContext* command_context,
                       IotaBuffer* result);

/** Encore the current state of this GoogLock trait. */
void GoogLock_get_state(GoogLock* self, IotaBuffer* result);

/** JSON Schema descriptor for the GoogLock trait. */
static const char kGoogLock_JsonSchema[];

#endif  // GOOG_LOCK_H_