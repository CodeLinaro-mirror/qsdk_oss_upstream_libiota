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

#include "include/iota/schema/traits/goog_video_inputs_enums.h"

const char* GoogVideoInputs_Errors_value_to_str(GoogVideoInputs_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    case 2:
      return "valueOutOfRange";
    case 4:
      return "invalidState";
    default:
      return "unknown";
  }
}

GoogVideoInputs_Errors GoogVideoInputs_Errors_buffer_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return GoogVideoInputs_ERROR_UNEXPECTED_ERROR;
  }
  if (iota_const_buffer_strcmp(buffer, "valueOutOfRange") == 0) {
    return GoogVideoInputs_ERROR_VALUE_OUT_OF_RANGE;
  }
  if (iota_const_buffer_strcmp(buffer, "invalidState") == 0) {
    return GoogVideoInputs_ERROR_INVALID_STATE;
  }
  return (GoogVideoInputs_Errors)0;
}

const char* GoogVideoInputs_InputType_value_to_str(
    GoogVideoInputs_InputType value) {
  switch (value) {
    case 1:
      return "other";
    case 2:
      return "component";
    case 3:
      return "composite";
    case 4:
      return "dvi";
    case 5:
      return "hdmi";
    case 6:
      return "rgb";
    case 7:
      return "svideo";
    case 8:
      return "tuner";
    case 9:
      return "usb";
    default:
      return "unknown";
  }
}

GoogVideoInputs_InputType GoogVideoInputs_InputType_buffer_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "other") == 0) {
    return GoogVideoInputs_INPUT_TYPE_OTHER;
  }
  if (iota_const_buffer_strcmp(buffer, "component") == 0) {
    return GoogVideoInputs_INPUT_TYPE_COMPONENT;
  }
  if (iota_const_buffer_strcmp(buffer, "composite") == 0) {
    return GoogVideoInputs_INPUT_TYPE_COMPOSITE;
  }
  if (iota_const_buffer_strcmp(buffer, "dvi") == 0) {
    return GoogVideoInputs_INPUT_TYPE_DVI;
  }
  if (iota_const_buffer_strcmp(buffer, "hdmi") == 0) {
    return GoogVideoInputs_INPUT_TYPE_HDMI;
  }
  if (iota_const_buffer_strcmp(buffer, "rgb") == 0) {
    return GoogVideoInputs_INPUT_TYPE_RGB;
  }
  if (iota_const_buffer_strcmp(buffer, "svideo") == 0) {
    return GoogVideoInputs_INPUT_TYPE_SVIDEO;
  }
  if (iota_const_buffer_strcmp(buffer, "tuner") == 0) {
    return GoogVideoInputs_INPUT_TYPE_TUNER;
  }
  if (iota_const_buffer_strcmp(buffer, "usb") == 0) {
    return GoogVideoInputs_INPUT_TYPE_USB;
  }
  return (GoogVideoInputs_InputType)0;
}
