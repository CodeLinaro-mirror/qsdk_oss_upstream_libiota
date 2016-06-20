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
// SOURCE: gwv/goog/device/light.proto

#ifndef GOOG_LIGHT_H_
#define GOOG_LIGHT_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "src/trait/trait.h"

#include "iota/trait/gen/goog_on_off.h"
#include "iota/trait/gen/goog_brightness.h"
#include "iota/trait/gen/goog_color_xy.h"
#ifdef __cplusplus
extern "C" {
#endif

// Forward declaration of main trait struct.
typedef struct GoogLight_ GoogLight;

/** State data for the GoogLight trait. */
typedef struct {
  char _empty;  // No fields.
} GoogLight_State;

/** Command handlers for the GoogLight trait. */
typedef struct { char _empty; } GoogLight_Handlers;

/** Nested traits for the GoogLight trait. */
typedef struct {
  GoogOnOff* power_switch;
  GoogBrightness* dimmer;
  GoogColorXY* color;
} GoogLight_Subtraits;

/** Allocate and initialize a new GoogLight trait. */
GoogLight* GoogLight_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogLight_set_callbacks(GoogLight* self, GoogLight_Handlers handlers);

/** Teardown and deallocate a GoogLight trait. */
void GoogLight_destroy(GoogLight* self);

/** Dispatch a command targeted at this GoogLight trait. */
IotaStatus GoogLight_dispatch(GoogLight* self,
                              IotaTraitCommandContext* command_context,
                              IotaBuffer* result);

/** Set the current state of this GoogLight trait. */
void GoogLight_set_state(GoogLight* self, const GoogLight_State* state);

/**
 * Copies the current state of this GoogLight trait into the
 * given pointer.
 */
void GoogLight_get_state(GoogLight* self, GoogLight_State* state);

/** JSON Schema descriptor for the GoogLight trait. */
extern const char kGoogLight_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // GOOG_LIGHT_H_
