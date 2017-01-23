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

#ifndef LIBIOTA_INCLUDE_IOTA_TEST_SIMPLE_ARRAYS_H_
#define LIBIOTA_INCLUDE_IOTA_TEST_SIMPLE_ARRAYS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "test/schema/include/traits/test_simple_arrays_enums.h"
#include "test/schema/include/traits/test_simple_arrays_maps.h"

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/schema/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

static const uint32_t kTestSimpleArrays_Id = 0x00000001;
static const char kTestSimpleArrays_Name[] = "_simpleArrays";

// Forward declaration of main trait struct.
typedef struct TestSimpleArrays_ TestSimpleArrays;

/** Callback for the NestedParams command. */
typedef IotaTraitCallbackStatus (*TestSimpleArrays_NestedParams_Handler)(
    TestSimpleArrays* self,
    TestSimpleArrays_NestedParams_Params* params,
    TestSimpleArrays_NestedParams_Results* result,
    TestSimpleArrays_Errors* errors,
    void* user_data);

/** Command handlers for the TestSimpleArrays trait. */
typedef struct {
  TestSimpleArrays_NestedParams_Handler nested_params;
} TestSimpleArrays_Handlers;

/** Allocate and initialize a new TestSimpleArrays trait. */
TestSimpleArrays* TestSimpleArrays_create(const char* name);

/**
 * Copies the callback handlers to this trait.
 */
void TestSimpleArrays_set_callbacks(TestSimpleArrays* self,
                                    void* user_data,
                                    TestSimpleArrays_Handlers handlers);

/** Teardown and deallocate a TestSimpleArrays trait. */
void TestSimpleArrays_destroy(TestSimpleArrays* self);

/** Dispatch a command targeted at this TestSimpleArrays trait. */
IotaStatus TestSimpleArrays_dispatch(TestSimpleArrays* self,
                                     IotaTraitCommandContext* command_context,
                                     IotaBuffer* result);

TestSimpleArrays_State* TestSimpleArrays_get_state(TestSimpleArrays* self);

/** JSON Schema descriptor for the TestSimpleArrays trait. */
extern const char kTestSimpleArrays_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_TEST_SIMPLE_ARRAYS_H_
