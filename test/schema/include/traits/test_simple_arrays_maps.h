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

#ifndef LIBIOTA_INCLUDE_IOTA_TEST_SIMPLE_ARRAYS_MAPS_H_
#define LIBIOTA_INCLUDE_IOTA_TEST_SIMPLE_ARRAYS_MAPS_H_

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "test/schema/include/traits/test_simple_arrays_enums.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/map.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TestSimpleArrays_SomeNestedData_Array_
    TestSimpleArrays_SomeNestedData_Array;

typedef void (*TestSimpleArrays_SomeNestedData_Array_OnChange)(
    TestSimpleArrays_SomeNestedData_Array* self,
    void* data);

typedef struct TestSimpleArrays_SomeNestedData_ TestSimpleArrays_SomeNestedData;

typedef void (*TestSimpleArrays_SomeNestedData_OnChange)(
    TestSimpleArrays_SomeNestedData* self,
    void* data);

/** Allocate and initialize a new TestSimpleArrays_SomeNestedData instance. */
TestSimpleArrays_SomeNestedData* TestSimpleArrays_SomeNestedData_create(
    TestSimpleArrays_SomeNestedData_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given TestSimpleArrays_SomeNestedData
 * instance. */
void TestSimpleArrays_SomeNestedData_destroy(
    TestSimpleArrays_SomeNestedData* self);

/** Initializes the given TestSimpleArrays_SomeNestedData instance. */
void TestSimpleArrays_SomeNestedData_init(
    TestSimpleArrays_SomeNestedData* self,
    TestSimpleArrays_SomeNestedData_OnChange on_change,
    void* on_change_data);

/** De-initializes the given TestSimpleArrays_SomeNestedData instance. */
void TestSimpleArrays_SomeNestedData_deinit(
    TestSimpleArrays_SomeNestedData* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool TestSimpleArrays_SomeNestedData_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus TestSimpleArrays_SomeNestedData_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus TestSimpleArrays_SomeNestedData_to_json(
    const TestSimpleArrays_SomeNestedData* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus TestSimpleArrays_SomeNestedData_update_from_json(
    TestSimpleArrays_SomeNestedData* self,
    const IotaConstBuffer* json);

#ifndef TestSimpleArrays_SomeNestedData_SIZEOF_ONE_NESTED_STRING
#define TestSimpleArrays_SomeNestedData_SIZEOF_ONE_NESTED_STRING 256
#endif

// The TestSimpleArrays_SomeNestedData_Data and TestSimpleArrays_SomeNestedData
// structs should only be accessed through the macros defined in
// include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  uint32_t one_nested_int;
  char one_nested_string
      [TestSimpleArrays_SomeNestedData_SIZEOF_ONE_NESTED_STRING];

  // The following fields should never be directly accessed.
  unsigned int has_one_nested_int : 1;
  unsigned int has_one_nested_string : 1;
} TestSimpleArrays_SomeNestedData_Data;

struct TestSimpleArrays_SomeNestedData_ {
  TestSimpleArrays_SomeNestedData_Data data_;
  TestSimpleArrays_SomeNestedData_OnChange on_change_;
  void* on_change_data_;

  void (*set_one_nested_int_)(TestSimpleArrays_SomeNestedData* self,
                              const uint32_t value);

  void (*del_one_nested_int_)(TestSimpleArrays_SomeNestedData* self);

  size_t (*set_one_nested_string_)(TestSimpleArrays_SomeNestedData* self,
                                   const char* value);

  void (*del_one_nested_string_)(TestSimpleArrays_SomeNestedData* self);
};

struct TestSimpleArrays_SomeNestedData_Array_ {
  TestSimpleArrays_SomeNestedData** items;
  uint32_t count;
  TestSimpleArrays_SomeNestedData_Array_OnChange on_change_;
  void* on_change_data_;
};

void TestSimpleArrays_SomeNestedData_Array_init(
    TestSimpleArrays_SomeNestedData_Array* self,
    TestSimpleArrays_SomeNestedData_Array_OnChange on_change,
    void* on_change_data);

IotaStatus TestSimpleArrays_SomeNestedData_Array_resize(
    TestSimpleArrays_SomeNestedData_Array* self,
    uint32_t count);

typedef struct TestSimpleArrays_SomeData_Array_ TestSimpleArrays_SomeData_Array;

typedef void (*TestSimpleArrays_SomeData_Array_OnChange)(
    TestSimpleArrays_SomeData_Array* self,
    void* data);

typedef struct TestSimpleArrays_SomeData_ TestSimpleArrays_SomeData;

typedef void (*TestSimpleArrays_SomeData_OnChange)(
    TestSimpleArrays_SomeData* self,
    void* data);

/** Allocate and initialize a new TestSimpleArrays_SomeData instance. */
TestSimpleArrays_SomeData* TestSimpleArrays_SomeData_create(
    TestSimpleArrays_SomeData_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given TestSimpleArrays_SomeData instance. */
void TestSimpleArrays_SomeData_destroy(TestSimpleArrays_SomeData* self);

/** Initializes the given TestSimpleArrays_SomeData instance. */
void TestSimpleArrays_SomeData_init(
    TestSimpleArrays_SomeData* self,
    TestSimpleArrays_SomeData_OnChange on_change,
    void* on_change_data);

/** De-initializes the given TestSimpleArrays_SomeData instance. */
void TestSimpleArrays_SomeData_deinit(TestSimpleArrays_SomeData* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool TestSimpleArrays_SomeData_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus TestSimpleArrays_SomeData_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus TestSimpleArrays_SomeData_to_json(
    const TestSimpleArrays_SomeData* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus TestSimpleArrays_SomeData_update_from_json(
    TestSimpleArrays_SomeData* self,
    const IotaConstBuffer* json);

// The TestSimpleArrays_SomeData_Data and TestSimpleArrays_SomeData structs
// should only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  TestSimpleArrays_SomeNestedData* one_nested_data;
  TestSimpleArrays_SomeNestedData_Array* nested_data_list;

  // The following fields should never be directly accessed.
  TestSimpleArrays_SomeNestedData store_one_nested_data;
  TestSimpleArrays_SomeNestedData_Array store_nested_data_list;
  unsigned int has_one_nested_data : 1;
  unsigned int has_nested_data_list : 1;
} TestSimpleArrays_SomeData_Data;

struct TestSimpleArrays_SomeData_ {
  TestSimpleArrays_SomeData_Data data_;
  TestSimpleArrays_SomeData_OnChange on_change_;
  void* on_change_data_;

  void (*set_one_nested_data_)(TestSimpleArrays_SomeData* self);

  void (*del_one_nested_data_)(TestSimpleArrays_SomeData* self);

  void (*set_nested_data_list_)(TestSimpleArrays_SomeData* self);

  void (*del_nested_data_list_)(TestSimpleArrays_SomeData* self);
};

struct TestSimpleArrays_SomeData_Array_ {
  TestSimpleArrays_SomeData** items;
  uint32_t count;
  TestSimpleArrays_SomeData_Array_OnChange on_change_;
  void* on_change_data_;
};

void TestSimpleArrays_SomeData_Array_init(
    TestSimpleArrays_SomeData_Array* self,
    TestSimpleArrays_SomeData_Array_OnChange on_change,
    void* on_change_data);

IotaStatus TestSimpleArrays_SomeData_Array_resize(
    TestSimpleArrays_SomeData_Array* self,
    uint32_t count);

typedef struct TestSimpleArrays_NestedParams_Params_
    TestSimpleArrays_NestedParams_Params;

typedef void (*TestSimpleArrays_NestedParams_Params_OnChange)(
    TestSimpleArrays_NestedParams_Params* self,
    void* data);

/** Allocate and initialize a new TestSimpleArrays_NestedParams_Params instance.
 */
TestSimpleArrays_NestedParams_Params*
TestSimpleArrays_NestedParams_Params_create(
    TestSimpleArrays_NestedParams_Params_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given TestSimpleArrays_NestedParams_Params
 * instance. */
void TestSimpleArrays_NestedParams_Params_destroy(
    TestSimpleArrays_NestedParams_Params* self);

/** Initializes the given TestSimpleArrays_NestedParams_Params instance. */
void TestSimpleArrays_NestedParams_Params_init(
    TestSimpleArrays_NestedParams_Params* self,
    TestSimpleArrays_NestedParams_Params_OnChange on_change,
    void* on_change_data);

/** De-initializes the given TestSimpleArrays_NestedParams_Params instance. */
void TestSimpleArrays_NestedParams_Params_deinit(
    TestSimpleArrays_NestedParams_Params* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool TestSimpleArrays_NestedParams_Params_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus TestSimpleArrays_NestedParams_Params_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus TestSimpleArrays_NestedParams_Params_to_json(
    const TestSimpleArrays_NestedParams_Params* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus TestSimpleArrays_NestedParams_Params_update_from_json(
    TestSimpleArrays_NestedParams_Params* self,
    const IotaConstBuffer* json);

// The TestSimpleArrays_NestedParams_Params_Data and
// TestSimpleArrays_NestedParams_Params structs should only be accessed through
// the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  TestSimpleArrays_SomeData* one_data;
  TestSimpleArrays_SomeData_Array* data_list;

  // The following fields should never be directly accessed.
  TestSimpleArrays_SomeData store_one_data;
  TestSimpleArrays_SomeData_Array store_data_list;
  unsigned int has_one_data : 1;
  unsigned int has_data_list : 1;
} TestSimpleArrays_NestedParams_Params_Data;

struct TestSimpleArrays_NestedParams_Params_ {
  TestSimpleArrays_NestedParams_Params_Data data_;
  TestSimpleArrays_NestedParams_Params_OnChange on_change_;
  void* on_change_data_;

  void (*set_one_data_)(TestSimpleArrays_NestedParams_Params* self);

  void (*del_one_data_)(TestSimpleArrays_NestedParams_Params* self);

  void (*set_data_list_)(TestSimpleArrays_NestedParams_Params* self);

  void (*del_data_list_)(TestSimpleArrays_NestedParams_Params* self);
};

typedef struct TestSimpleArrays_NestedParams_Results_
    TestSimpleArrays_NestedParams_Results;

typedef void (*TestSimpleArrays_NestedParams_Results_OnChange)(
    TestSimpleArrays_NestedParams_Results* self,
    void* data);

/** Allocate and initialize a new TestSimpleArrays_NestedParams_Results
 * instance. */
TestSimpleArrays_NestedParams_Results*
TestSimpleArrays_NestedParams_Results_create(
    TestSimpleArrays_NestedParams_Results_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given TestSimpleArrays_NestedParams_Results
 * instance. */
void TestSimpleArrays_NestedParams_Results_destroy(
    TestSimpleArrays_NestedParams_Results* self);

/** Initializes the given TestSimpleArrays_NestedParams_Results instance. */
void TestSimpleArrays_NestedParams_Results_init(
    TestSimpleArrays_NestedParams_Results* self,
    TestSimpleArrays_NestedParams_Results_OnChange on_change,
    void* on_change_data);

/** De-initializes the given TestSimpleArrays_NestedParams_Results instance. */
void TestSimpleArrays_NestedParams_Results_deinit(
    TestSimpleArrays_NestedParams_Results* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool TestSimpleArrays_NestedParams_Results_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus TestSimpleArrays_NestedParams_Results_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus TestSimpleArrays_NestedParams_Results_to_json(
    const TestSimpleArrays_NestedParams_Results* self,
    IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus TestSimpleArrays_NestedParams_Results_update_from_json(
    TestSimpleArrays_NestedParams_Results* self,
    const IotaConstBuffer* json);

// The TestSimpleArrays_NestedParams_Results_Data and
// TestSimpleArrays_NestedParams_Results structs should only be accessed through
// the macros defined in include/iota/map.h.

typedef struct {
  char _empty;  // No fields.
} TestSimpleArrays_NestedParams_Results_Data;

struct TestSimpleArrays_NestedParams_Results_ {
  TestSimpleArrays_NestedParams_Results_Data data_;
  TestSimpleArrays_NestedParams_Results_OnChange on_change_;
  void* on_change_data_;
};

typedef struct TestSimpleArrays_State_ TestSimpleArrays_State;

typedef void (*TestSimpleArrays_State_OnChange)(TestSimpleArrays_State* self,
                                                void* data);

/** Allocate and initialize a new TestSimpleArrays_State instance. */
TestSimpleArrays_State* TestSimpleArrays_State_create(
    TestSimpleArrays_State_OnChange on_change,
    void* on_change_data);

/** Deinitialize and deallocate the given TestSimpleArrays_State instance. */
void TestSimpleArrays_State_destroy(TestSimpleArrays_State* self);

/** Initializes the given TestSimpleArrays_State instance. */
void TestSimpleArrays_State_init(TestSimpleArrays_State* self,
                                 TestSimpleArrays_State_OnChange on_change,
                                 void* on_change_data);

/** De-initializes the given TestSimpleArrays_State instance. */
void TestSimpleArrays_State_deinit(TestSimpleArrays_State* self);

/**
 * This function can be used as an IotaJsonObjectCallback (defined in
 * include/iota/json_encoder.h), in order to encode the contents of this map
 * as JSON.
 */
bool TestSimpleArrays_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data);

/**
 * This function can be used as an IotaJsonDecodeCallback (defined in
 * include/iota/json_parser.h), in order to update the this map with tokenized
 * JSON data.
 */
IotaStatus TestSimpleArrays_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data);

/**
 * Writes a json represntation of the map to the provided buffer.
 */
IotaStatus TestSimpleArrays_State_to_json(const TestSimpleArrays_State* self,
                                          IotaBuffer* result);

/**
 * Updates the map according to the data in the provided json buffer.
 */
IotaStatus TestSimpleArrays_State_update_from_json(TestSimpleArrays_State* self,
                                                   const IotaConstBuffer* json);

// The TestSimpleArrays_State_Data and TestSimpleArrays_State structs should
// only be accessed through the macros defined in include/iota/map.h.

typedef struct {
  // These 2 fields should be accessed via IOTA_MAP_HAS,
  // IOTA_MAP_GET, IOTA_MAP_SET, and IOTA_MAP_DEL.
  TestSimpleArrays_SomeData* one_data;
  TestSimpleArrays_SomeData_Array* data_list;

  // The following fields should never be directly accessed.
  TestSimpleArrays_SomeData store_one_data;
  TestSimpleArrays_SomeData_Array store_data_list;
  unsigned int has_one_data : 1;
  unsigned int has_data_list : 1;
} TestSimpleArrays_State_Data;

struct TestSimpleArrays_State_ {
  TestSimpleArrays_State_Data data_;
  TestSimpleArrays_State_OnChange on_change_;
  void* on_change_data_;

  void (*set_one_data_)(TestSimpleArrays_State* self);

  void (*del_one_data_)(TestSimpleArrays_State* self);

  void (*set_data_list_)(TestSimpleArrays_State* self);

  void (*del_data_list_)(TestSimpleArrays_State* self);
};

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_TEST_SIMPLE_ARRAYS_MAPS_H_
