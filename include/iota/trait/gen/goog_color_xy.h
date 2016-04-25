// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// DATE: 2016-04-25 17:23:40.494524
// SOURCE: gwv/vendor/goog/traits/color_xy.proto

#ifndef GOOG_COLOR_XY_H_
#define GOOG_COLOR_XY_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "src/trait/trait.h"

// Forward declaration of main trait struct.
typedef struct GoogColorXY_ GoogColorXY;

typedef enum {
  GoogColorXY_ERROR_UNKNOWN = 0,
  GoogColorXY_ERROR_COLOR_OUT_OF_RANGE = 1,
} GoogColorXY_Errors;

/** ColorCoordinate object for the GoogColorXY trait. */
typedef struct {
  float colorY;
  float colorX;
} GoogColorXY_ColorCoordinate;

/** State data for the GoogColorXY trait. */
typedef struct {
  GoogColorXY_ColorCoordinate color_cap_green;
  GoogColorXY_ColorCoordinate color_setting;
  GoogColorXY_ColorCoordinate color_cap_blue;
  GoogColorXY_ColorCoordinate color_cap_red;
} GoogColorXY_State;

/** Parameters struct for the SetConfig command. */
typedef struct {
  GoogColorXY_ColorCoordinate color_setting;
} GoogColorXY_SetConfig_Params;

/** Results struct for the SetConfig command. */
typedef struct {
} GoogColorXY_SetConfig_Results;

/** Callback for the SetConfig command. */
typedef GoogColorXY_Errors (*GoogColorXY_SetConfig_Handler)(
    GoogColorXY* self,
    GoogColorXY_SetConfig_Params* params,
    GoogColorXY_SetConfig_Results* result);

typedef struct {
  GoogColorXY_SetConfig_Handler set_config;
} GoogColorXY_Handlers;

/** Allocate and initialize a new GoogColorXY trait. */
GoogColorXY* GoogColorXY_create(const char* name);

/** Teardown and deallocate a GoogColorXY trait. */
void GoogColorXY_destroy(GoogColorXY* self);

/** Dispatch a command targeted at this GoogColorXY trait. */
void GoogColorXY_dispatch(GoogColorXY* self,
                          IotaTraitCommandContext* command_context,
                          IotaBuffer* result);

/** Encode the current state of this GoogColorXY trait. */
void GoogColorXY_get_state(GoogColorXY* self, IotaBuffer* result);

/** JSON Schema descriptor for the GoogColorXY trait. */
static const char kGoogColorXY_JsonSchema[];

#endif  // GOOG_COLOR_XY_H_