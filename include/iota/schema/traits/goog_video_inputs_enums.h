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
// SOURCE: gwv/goog/traits/video_inputs.proto

#ifndef LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_ENUMS_H_
#define LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_ENUMS_H_

#include "iota/const_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  GoogVideoInputs_ERROR_UNKNOWN = 0,
  GoogVideoInputs_ERROR_UNEXPECTED_ERROR = 1,
  GoogVideoInputs_ERROR_VALUE_OUT_OF_RANGE = 2,
  GoogVideoInputs_ERROR_INVALID_STATE = 4,
} GoogVideoInputs_Errors;

/** Convert a GoogVideoInputs_Errors enum value to a string. */
const char* GoogVideoInputs_Errors_value_to_str(GoogVideoInputs_Errors value);

/** Convert a GoogVideoInputs_Errors enum string from an IotaConstBuffer to a
 * value. */
GoogVideoInputs_Errors GoogVideoInputs_Errors_buffer_to_value(
    const IotaConstBuffer* buffer);

typedef enum {
  GoogVideoInputs_INPUT_TYPE_UNKNOWN = 0,
  GoogVideoInputs_INPUT_TYPE_OTHER = 1,
  GoogVideoInputs_INPUT_TYPE_COMPONENT = 2,
  GoogVideoInputs_INPUT_TYPE_COMPOSITE = 3,
  GoogVideoInputs_INPUT_TYPE_DVI = 4,
  GoogVideoInputs_INPUT_TYPE_HDMI = 5,
  GoogVideoInputs_INPUT_TYPE_RGB = 6,
  GoogVideoInputs_INPUT_TYPE_SVIDEO = 7,
  GoogVideoInputs_INPUT_TYPE_TUNER = 8,
  GoogVideoInputs_INPUT_TYPE_USB = 9,
} GoogVideoInputs_InputType;

/** Convert a GoogVideoInputs_InputType enum value to a string. */
const char* GoogVideoInputs_InputType_value_to_str(
    GoogVideoInputs_InputType value);

/** Convert a GoogVideoInputs_InputType enum string from an IotaConstBuffer to a
 * value. */
GoogVideoInputs_InputType GoogVideoInputs_InputType_buffer_to_value(
    const IotaConstBuffer* buffer);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_GOOG_VIDEO_INPUTS_ENUMS_H_
