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
// SOURCE: gwv/test/basic_arrays.proto

#include "test/schema/include/traits/test_simple_arrays_enums.h"

const char* TestSimpleArrays_Errors_value_to_str(
    TestSimpleArrays_Errors value) {
  switch (value) {
    case 1:
      return "unexpectedError";
    default:
      return "unknown";
  }
}

TestSimpleArrays_Errors TestSimpleArrays_Errors_buffer_to_value(
    const IotaConstBuffer* buffer) {
  if (iota_const_buffer_strcmp(buffer, "unexpectedError") == 0) {
    return TestSimpleArrays_ERROR_UNEXPECTED_ERROR;
  }
  return (TestSimpleArrays_Errors)0;
}
