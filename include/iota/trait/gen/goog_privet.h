// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/vendor/goog/traits/privet.proto

#ifndef GOOG_PRIVET_H_
#define GOOG_PRIVET_H_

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
typedef struct GoogPrivet_ GoogPrivet;

typedef enum {
  GoogPrivet_ERROR_UNKNOWN = 0,
} GoogPrivet_Errors;

typedef enum {
  GoogPrivet_MAX_ROLE_UNKNOWN = 0,
  GoogPrivet_MAX_ROLE_NONE = 1,
  GoogPrivet_MAX_ROLE_VIEWER = 2,
  GoogPrivet_MAX_ROLE_USER = 3,
  GoogPrivet_MAX_ROLE_MANAGER = 4,
} GoogPrivet_MaxRole;

/** State data for the GoogPrivet trait. */
#ifndef GoogPrivet_State_SIZEOF_API_VERSION
#define GoogPrivet_State_SIZEOF_API_VERSION 512
#endif
typedef struct {
  GoogPrivet_MaxRole max_role_for_anonymous_access;
  bool is_local_access_enabled;
  char api_version[GoogPrivet_State_SIZEOF_API_VERSION];
} GoogPrivet_State;

/** Parameters struct for the SetConfig command. */
typedef struct {
  GoogPrivet_MaxRole max_role_for_anonymous_access;
  bool is_local_access_enabled;
} GoogPrivet_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
  char _empty;  // No fields.
} GoogPrivet_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef IotaStatus (*GoogPrivet_SetConfig_Handler)(
    GoogPrivet* self,
    GoogPrivet_SetConfig_Params* params,
    GoogPrivet_SetConfig_Results* result,
    GoogPrivet_Errors* errors);

typedef struct { GoogPrivet_SetConfig_Handler set_config; } GoogPrivet_Handlers;

/** Allocate and initialize a new GoogPrivet trait. */
GoogPrivet* GoogPrivet_create(const char* name);

/**
 * Copies the callback handlers to this trait.  The handlers
 * parameter need not persist.
 */
void GoogPrivet_set_callbacks(GoogPrivet* self,
                              const GoogPrivet_Handlers* handlers);

/** Teardown and deallocate a GoogPrivet trait. */
void GoogPrivet_destroy(GoogPrivet* self);

/** Dispatch a command targeted at this GoogPrivet trait. */
void GoogPrivet_dispatch(GoogPrivet* self,
                         IotaTraitCommandContext* command_context,
                         IotaBuffer* result);

/** Encode the current state of this GoogPrivet trait. */
void GoogPrivet_get_state(GoogPrivet* self, IotaBuffer* result);

/** JSON Schema descriptor for the GoogPrivet trait. */
extern const char kGoogPrivet_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // GOOG_PRIVET_H_