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

#include "test/schema/include/traits/test_simple_arrays_maps.h"

#include "iota/alloc.h"
#include "iota/macro.h"

void TestSimpleArrays_SomeNestedData_on_change_(
    TestSimpleArrays_SomeNestedData* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool TestSimpleArrays_SomeNestedData_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const TestSimpleArrays_SomeNestedData* self =
      (const TestSimpleArrays_SomeNestedData*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_one_nested_int) {
    pair = iota_json_object_pair("oneNestedInt",
                                 iota_json_uint32(self->data_.one_nested_int));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_one_nested_string) {
    pair = iota_json_object_pair(
        "oneNestedString", iota_json_string(self->data_.one_nested_string));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus TestSimpleArrays_SomeNestedData_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  TestSimpleArrays_SomeNestedData* self =
      (TestSimpleArrays_SomeNestedData*)data;

  IotaField config_params_table[] = {
      iota_field_unsigned_integer("oneNestedInt", &self->data_.one_nested_int,
                                  kIotaFieldOptional, 0, UINT32_MAX),

      iota_field_string("oneNestedString", &self->data_.one_nested_string[0],
                        kIotaFieldOptional,
                        sizeof(self->data_.one_nested_string)),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_one_nested_int = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_one_nested_string = true;
  }

  return status;
}

IotaStatus TestSimpleArrays_SomeNestedData_to_json(
    const TestSimpleArrays_SomeNestedData* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      TestSimpleArrays_SomeNestedData_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus TestSimpleArrays_SomeNestedData_update_from_json(
    TestSimpleArrays_SomeNestedData* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return TestSimpleArrays_SomeNestedData_json_decode_callback(&json_context, 0,
                                                              self);
}

void TestSimpleArrays_SomeNestedData_set_one_nested_int_(
    TestSimpleArrays_SomeNestedData* self,
    const uint32_t value) {
  bool did_change =
      (!self->data_.has_one_nested_int || self->data_.one_nested_int != value);
  if (did_change) {
    self->data_.has_one_nested_int = 1;
    self->data_.one_nested_int = value;
    TestSimpleArrays_SomeNestedData_on_change_(self);
  }
}

void TestSimpleArrays_SomeNestedData_del_one_nested_int_(
    TestSimpleArrays_SomeNestedData* self) {
  if (!self->data_.has_one_nested_int) {
    return;
  }

  self->data_.has_one_nested_int = 0;
  self->data_.one_nested_int = (uint32_t)0;
  TestSimpleArrays_SomeNestedData_on_change_(self);
}

size_t TestSimpleArrays_SomeNestedData_set_one_nested_string_(
    TestSimpleArrays_SomeNestedData* self,
    const char* value) {
  size_t capacity = sizeof(self->data_.one_nested_string);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.one_nested_string[i] != value[i]) {
      self->data_.one_nested_string[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_one_nested_string || did_change) {
    self->data_.has_one_nested_string = 1;
    TestSimpleArrays_SomeNestedData_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void TestSimpleArrays_SomeNestedData_del_one_nested_string_(
    TestSimpleArrays_SomeNestedData* self) {
  if (!self->data_.has_one_nested_string) {
    return;
  }

  self->data_.has_one_nested_string = 0;
  memset(&self->data_.one_nested_string, 0,
         sizeof(self->data_.one_nested_string));
  TestSimpleArrays_SomeNestedData_on_change_(self);
}

TestSimpleArrays_SomeNestedData* TestSimpleArrays_SomeNestedData_create(
    TestSimpleArrays_SomeNestedData_OnChange on_change,
    void* on_change_data) {
  TestSimpleArrays_SomeNestedData* self =
      IOTA_ALLOC(sizeof(TestSimpleArrays_SomeNestedData));
  TestSimpleArrays_SomeNestedData_init(self, on_change, on_change_data);
  return self;
}

void TestSimpleArrays_SomeNestedData_destroy(
    TestSimpleArrays_SomeNestedData* self) {
  TestSimpleArrays_SomeNestedData_deinit(self);
  IOTA_FREE(self);
}

void TestSimpleArrays_SomeNestedData_init(
    TestSimpleArrays_SomeNestedData* self,
    TestSimpleArrays_SomeNestedData_OnChange on_change,
    void* on_change_data) {
  *self = (TestSimpleArrays_SomeNestedData){
      .data_ = (TestSimpleArrays_SomeNestedData_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_one_nested_int_ =
          TestSimpleArrays_SomeNestedData_set_one_nested_int_,
      .del_one_nested_int_ =
          TestSimpleArrays_SomeNestedData_del_one_nested_int_,
      .set_one_nested_string_ =
          TestSimpleArrays_SomeNestedData_set_one_nested_string_,
      .del_one_nested_string_ =
          TestSimpleArrays_SomeNestedData_del_one_nested_string_,
  };
}

void TestSimpleArrays_SomeNestedData_deinit(
    TestSimpleArrays_SomeNestedData* self) {}

void TestSimpleArrays_SomeNestedData_Array_init(
    TestSimpleArrays_SomeNestedData_Array* self,
    TestSimpleArrays_SomeNestedData_Array_OnChange on_change,
    void* on_change_data) {
  self->items = NULL;
  self->count = 0;
  self->on_change_ = on_change;
  self->on_change_data_ = on_change_data;
}

void TestSimpleArrays_SomeNestedData_Array_on_item_change_(
    TestSimpleArrays_SomeNestedData* item,
    void* data) {
  TestSimpleArrays_SomeNestedData_Array* self =
      (TestSimpleArrays_SomeNestedData_Array*)data;
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

IotaStatus TestSimpleArrays_SomeNestedData_Array_resize(
    TestSimpleArrays_SomeNestedData_Array* self,
    uint32_t count) {
  if (self->count == count) {
    return kIotaStatusSuccess;
  }

  if (count == 0) {
    for (uint32_t i = 0; i < self->count; i++) {
      TestSimpleArrays_SomeNestedData_destroy(self->items[i]);
    }

    IOTA_FREE(self->items);
    self->count = 0;
    self->items = NULL;
  } else if (count < self->count) {
    for (uint32_t i = self->count - 1; i >= count; i--) {
      TestSimpleArrays_SomeNestedData_destroy(self->items[i]);
      self->items[i] = NULL;
    }
    self->count = count;
  } else {
    void* items =
        IOTA_ALLOC(count * sizeof(TestSimpleArrays_SomeNestedData_Array*));
    if (!items) {
      return kIotaStatusNullPointer;
    }
    memcpy(items, self->items,
           self->count * sizeof(TestSimpleArrays_SomeNestedData_Array*));
    IOTA_FREE(self->items);
    self->items = items;

    for (uint32_t i = self->count; i < count; i++) {
      self->items[i] = TestSimpleArrays_SomeNestedData_create(
          TestSimpleArrays_SomeNestedData_Array_on_item_change_, self);
      if (!self->items[i]) {
        return kIotaStatusNullPointer;
      }

      // Update count in this loop so that we keep an accurate track of
      // what to free in the event that IOTA_ALLOC fails on the next iteration
      // of this loop.
      self->count = i + 1;
    }
  }

  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }

  return kIotaStatusSuccess;
}
bool TestSimpleArrays_SomeNestedData_Array_json_encode_callback(
    IotaJsonArrayCallbackContext* context,
    const void* data) {
  const TestSimpleArrays_SomeNestedData_Array* self =
      (const TestSimpleArrays_SomeNestedData_Array*)data;
  IotaJsonValue value = {};

  for (uint32_t i = 0; i < self->count; ++i) {
    value = iota_json_object_callback(
        TestSimpleArrays_SomeNestedData_json_encode_callback, self->items[i]);
    if (!iota_json_array_callback_append(context, &value)) {
      return false;
    }
  }
  return true;
}

IOTA_PRAGMA_DIAG_PUSH;
#if IOTA_GCC_VER_REQ(4, 7)
IOTA_PRAGMA_DIAG_IGNORE("-Wstack-usage=");
#endif
IotaStatus TestSimpleArrays_SomeNestedData_Array_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    int size,
    void* data) {
  TestSimpleArrays_SomeNestedData_Array* self =
      (TestSimpleArrays_SomeNestedData_Array*)data;
  if (self->count != size) {
    TestSimpleArrays_SomeNestedData_Array_resize(self, size);
    if (self == NULL) {
      return kIotaStatusJsonParserFailed;
    }
  }

  IotaField config_params_table[self->count];
  for (uint32_t i = 0; i < self->count; ++i) {
    const IotaField element_callback = iota_field_decode_callback(
        "", TestSimpleArrays_SomeNestedData_json_decode_callback,
        self->items[i], kIotaFieldRequired);
    memcpy(&config_params_table[i], &element_callback, sizeof(IotaField));
  }

  IotaStatus status = iota_scan_json(json_context, config_params_table,
                                     self->count, parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }
  return kIotaStatusSuccess;
}
IOTA_PRAGMA_DIAG_POP;

void TestSimpleArrays_SomeData_on_change_(TestSimpleArrays_SomeData* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool TestSimpleArrays_SomeData_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const TestSimpleArrays_SomeData* self =
      (const TestSimpleArrays_SomeData*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_one_nested_data) {
    pair = iota_json_object_pair(
        "oneNestedData",
        iota_json_object_callback(
            TestSimpleArrays_SomeNestedData_json_encode_callback,
            self->data_.one_nested_data));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_nested_data_list) {
    pair = iota_json_object_pair(
        "nestedDataList",
        iota_json_array_callback(
            TestSimpleArrays_SomeNestedData_Array_json_encode_callback,
            self->data_.nested_data_list));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus TestSimpleArrays_SomeData_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  TestSimpleArrays_SomeData* self = (TestSimpleArrays_SomeData*)data;

  IotaField config_params_table[] = {
      iota_field_decode_callback(
          "oneNestedData", TestSimpleArrays_SomeNestedData_json_decode_callback,
          self->data_.one_nested_data, kIotaFieldOptional),

      iota_field_array_decode_callback(
          "nestedDataList",
          TestSimpleArrays_SomeNestedData_Array_json_decode_callback,
          self->data_.nested_data_list, kIotaFieldOptional),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_one_nested_data = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_nested_data_list = true;
  }

  return status;
}

IotaStatus TestSimpleArrays_SomeData_to_json(
    const TestSimpleArrays_SomeData* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      TestSimpleArrays_SomeData_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus TestSimpleArrays_SomeData_update_from_json(
    TestSimpleArrays_SomeData* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return TestSimpleArrays_SomeData_json_decode_callback(&json_context, 0, self);
}

void TestSimpleArrays_SomeData_set_one_nested_data_(
    TestSimpleArrays_SomeData* self) {
  if (!self->data_.has_one_nested_data) {
    self->data_.has_one_nested_data = 1;
    TestSimpleArrays_SomeData_on_change_(self);
  }
}

void TestSimpleArrays_SomeData_del_one_nested_data_(
    TestSimpleArrays_SomeData* self) {
  if (!self->data_.has_one_nested_data) {
    return;
  }

  self->data_.has_one_nested_data = 0;
  self->data_.store_one_nested_data.data_ =
      (TestSimpleArrays_SomeNestedData_Data){};
  TestSimpleArrays_SomeData_on_change_(self);
}

void TestSimpleArrays_SomeData_on_one_nested_data_change_(
    TestSimpleArrays_SomeNestedData* nested_map,
    void* data) {
  TestSimpleArrays_SomeData* outer_map = data;
  outer_map->data_.has_one_nested_data = 1;
  TestSimpleArrays_SomeData_on_change_(outer_map);
}

void TestSimpleArrays_SomeData_set_nested_data_list_(
    TestSimpleArrays_SomeData* self) {
  if (!self->data_.has_nested_data_list) {
    self->data_.has_nested_data_list = 1;
    TestSimpleArrays_SomeData_on_change_(self);
  }
}

void TestSimpleArrays_SomeData_del_nested_data_list_(
    TestSimpleArrays_SomeData* self) {
  if (!self->data_.has_nested_data_list) {
    return;
  }

  self->data_.has_nested_data_list = 0;
  for (uint32_t i = 0; i < self->data_.nested_data_list->count; i++) {
    self->data_.store_nested_data_list.items[i]->data_ =
        (TestSimpleArrays_SomeNestedData_Data){};
  }
  TestSimpleArrays_SomeData_on_change_(self);
}

void TestSimpleArrays_SomeData_on_nested_data_list_change_(
    TestSimpleArrays_SomeNestedData_Array* nested_array,
    void* data) {
  TestSimpleArrays_SomeData* outer_map = data;
  outer_map->data_.has_nested_data_list = (nested_array->count > 0);
  TestSimpleArrays_SomeData_on_change_(outer_map);
}

TestSimpleArrays_SomeData* TestSimpleArrays_SomeData_create(
    TestSimpleArrays_SomeData_OnChange on_change,
    void* on_change_data) {
  TestSimpleArrays_SomeData* self =
      IOTA_ALLOC(sizeof(TestSimpleArrays_SomeData));
  TestSimpleArrays_SomeData_init(self, on_change, on_change_data);
  return self;
}

void TestSimpleArrays_SomeData_destroy(TestSimpleArrays_SomeData* self) {
  TestSimpleArrays_SomeData_deinit(self);
  IOTA_FREE(self);
}

void TestSimpleArrays_SomeData_init(
    TestSimpleArrays_SomeData* self,
    TestSimpleArrays_SomeData_OnChange on_change,
    void* on_change_data) {
  *self = (TestSimpleArrays_SomeData){
      .data_ = (TestSimpleArrays_SomeData_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_one_nested_data_ = TestSimpleArrays_SomeData_set_one_nested_data_,
      .del_one_nested_data_ = TestSimpleArrays_SomeData_del_one_nested_data_,
      .set_nested_data_list_ = TestSimpleArrays_SomeData_set_nested_data_list_,
      .del_nested_data_list_ = TestSimpleArrays_SomeData_del_nested_data_list_,
  };

  self->data_.one_nested_data = &self->data_.store_one_nested_data;
  TestSimpleArrays_SomeNestedData_init(
      self->data_.one_nested_data,
      TestSimpleArrays_SomeData_on_one_nested_data_change_, self);
  self->data_.nested_data_list = &self->data_.store_nested_data_list;
  TestSimpleArrays_SomeNestedData_Array_init(
      self->data_.nested_data_list,
      TestSimpleArrays_SomeData_on_nested_data_list_change_, self);
}

void TestSimpleArrays_SomeData_deinit(TestSimpleArrays_SomeData* self) {
  TestSimpleArrays_SomeNestedData_deinit(self->data_.one_nested_data);
  TestSimpleArrays_SomeNestedData_Array_resize(self->data_.nested_data_list, 0);
}

void TestSimpleArrays_SomeData_Array_init(
    TestSimpleArrays_SomeData_Array* self,
    TestSimpleArrays_SomeData_Array_OnChange on_change,
    void* on_change_data) {
  self->items = NULL;
  self->count = 0;
  self->on_change_ = on_change;
  self->on_change_data_ = on_change_data;
}

void TestSimpleArrays_SomeData_Array_on_item_change_(
    TestSimpleArrays_SomeData* item,
    void* data) {
  TestSimpleArrays_SomeData_Array* self =
      (TestSimpleArrays_SomeData_Array*)data;
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

IotaStatus TestSimpleArrays_SomeData_Array_resize(
    TestSimpleArrays_SomeData_Array* self,
    uint32_t count) {
  if (self->count == count) {
    return kIotaStatusSuccess;
  }

  if (count == 0) {
    for (uint32_t i = 0; i < self->count; i++) {
      TestSimpleArrays_SomeData_destroy(self->items[i]);
    }

    IOTA_FREE(self->items);
    self->count = 0;
    self->items = NULL;
  } else if (count < self->count) {
    for (uint32_t i = self->count - 1; i >= count; i--) {
      TestSimpleArrays_SomeData_destroy(self->items[i]);
      self->items[i] = NULL;
    }
    self->count = count;
  } else {
    void* items = IOTA_ALLOC(count * sizeof(TestSimpleArrays_SomeData_Array*));
    if (!items) {
      return kIotaStatusNullPointer;
    }
    memcpy(items, self->items,
           self->count * sizeof(TestSimpleArrays_SomeData_Array*));
    IOTA_FREE(self->items);
    self->items = items;

    for (uint32_t i = self->count; i < count; i++) {
      self->items[i] = TestSimpleArrays_SomeData_create(
          TestSimpleArrays_SomeData_Array_on_item_change_, self);
      if (!self->items[i]) {
        return kIotaStatusNullPointer;
      }

      // Update count in this loop so that we keep an accurate track of
      // what to free in the event that IOTA_ALLOC fails on the next iteration
      // of this loop.
      self->count = i + 1;
    }
  }

  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }

  return kIotaStatusSuccess;
}
bool TestSimpleArrays_SomeData_Array_json_encode_callback(
    IotaJsonArrayCallbackContext* context,
    const void* data) {
  const TestSimpleArrays_SomeData_Array* self =
      (const TestSimpleArrays_SomeData_Array*)data;
  IotaJsonValue value = {};

  for (uint32_t i = 0; i < self->count; ++i) {
    value = iota_json_object_callback(
        TestSimpleArrays_SomeData_json_encode_callback, self->items[i]);
    if (!iota_json_array_callback_append(context, &value)) {
      return false;
    }
  }
  return true;
}

IOTA_PRAGMA_DIAG_PUSH;
#if IOTA_GCC_VER_REQ(4, 7)
IOTA_PRAGMA_DIAG_IGNORE("-Wstack-usage=");
#endif
IotaStatus TestSimpleArrays_SomeData_Array_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    int size,
    void* data) {
  TestSimpleArrays_SomeData_Array* self =
      (TestSimpleArrays_SomeData_Array*)data;
  if (self->count != size) {
    TestSimpleArrays_SomeData_Array_resize(self, size);
    if (self == NULL) {
      return kIotaStatusJsonParserFailed;
    }
  }

  IotaField config_params_table[self->count];
  for (uint32_t i = 0; i < self->count; ++i) {
    const IotaField element_callback = iota_field_decode_callback(
        "", TestSimpleArrays_SomeData_json_decode_callback, self->items[i],
        kIotaFieldRequired);
    memcpy(&config_params_table[i], &element_callback, sizeof(IotaField));
  }

  IotaStatus status = iota_scan_json(json_context, config_params_table,
                                     self->count, parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }
  return kIotaStatusSuccess;
}
IOTA_PRAGMA_DIAG_POP;

void TestSimpleArrays_NestedParams_Params_on_change_(
    TestSimpleArrays_NestedParams_Params* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool TestSimpleArrays_NestedParams_Params_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const TestSimpleArrays_NestedParams_Params* self =
      (const TestSimpleArrays_NestedParams_Params*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_one_data) {
    pair = iota_json_object_pair(
        "oneData", iota_json_object_callback(
                       TestSimpleArrays_SomeData_json_encode_callback,
                       self->data_.one_data));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_data_list) {
    pair = iota_json_object_pair(
        "dataList", iota_json_array_callback(
                        TestSimpleArrays_SomeData_Array_json_encode_callback,
                        self->data_.data_list));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus TestSimpleArrays_NestedParams_Params_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  TestSimpleArrays_NestedParams_Params* self =
      (TestSimpleArrays_NestedParams_Params*)data;

  IotaField config_params_table[] = {
      iota_field_decode_callback("oneData",
                                 TestSimpleArrays_SomeData_json_decode_callback,
                                 self->data_.one_data, kIotaFieldOptional),

      iota_field_array_decode_callback(
          "dataList", TestSimpleArrays_SomeData_Array_json_decode_callback,
          self->data_.data_list, kIotaFieldOptional),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_one_data = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_data_list = true;
  }

  return status;
}

IotaStatus TestSimpleArrays_NestedParams_Params_to_json(
    const TestSimpleArrays_NestedParams_Params* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      TestSimpleArrays_NestedParams_Params_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus TestSimpleArrays_NestedParams_Params_update_from_json(
    TestSimpleArrays_NestedParams_Params* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return TestSimpleArrays_NestedParams_Params_json_decode_callback(
      &json_context, 0, self);
}

void TestSimpleArrays_NestedParams_Params_set_one_data_(
    TestSimpleArrays_NestedParams_Params* self) {
  if (!self->data_.has_one_data) {
    self->data_.has_one_data = 1;
    TestSimpleArrays_NestedParams_Params_on_change_(self);
  }
}

void TestSimpleArrays_NestedParams_Params_del_one_data_(
    TestSimpleArrays_NestedParams_Params* self) {
  if (!self->data_.has_one_data) {
    return;
  }

  self->data_.has_one_data = 0;
  self->data_.store_one_data.data_ = (TestSimpleArrays_SomeData_Data){};
  TestSimpleArrays_NestedParams_Params_on_change_(self);
}

void TestSimpleArrays_NestedParams_Params_on_one_data_change_(
    TestSimpleArrays_SomeData* nested_map,
    void* data) {
  TestSimpleArrays_NestedParams_Params* outer_map = data;
  outer_map->data_.has_one_data = 1;
  TestSimpleArrays_NestedParams_Params_on_change_(outer_map);
}

void TestSimpleArrays_NestedParams_Params_set_data_list_(
    TestSimpleArrays_NestedParams_Params* self) {
  if (!self->data_.has_data_list) {
    self->data_.has_data_list = 1;
    TestSimpleArrays_NestedParams_Params_on_change_(self);
  }
}

void TestSimpleArrays_NestedParams_Params_del_data_list_(
    TestSimpleArrays_NestedParams_Params* self) {
  if (!self->data_.has_data_list) {
    return;
  }

  self->data_.has_data_list = 0;
  for (uint32_t i = 0; i < self->data_.data_list->count; i++) {
    self->data_.store_data_list.items[i]->data_ =
        (TestSimpleArrays_SomeData_Data){};
  }
  TestSimpleArrays_NestedParams_Params_on_change_(self);
}

void TestSimpleArrays_NestedParams_Params_on_data_list_change_(
    TestSimpleArrays_SomeData_Array* nested_array,
    void* data) {
  TestSimpleArrays_NestedParams_Params* outer_map = data;
  outer_map->data_.has_data_list = (nested_array->count > 0);
  TestSimpleArrays_NestedParams_Params_on_change_(outer_map);
}

TestSimpleArrays_NestedParams_Params*
TestSimpleArrays_NestedParams_Params_create(
    TestSimpleArrays_NestedParams_Params_OnChange on_change,
    void* on_change_data) {
  TestSimpleArrays_NestedParams_Params* self =
      IOTA_ALLOC(sizeof(TestSimpleArrays_NestedParams_Params));
  TestSimpleArrays_NestedParams_Params_init(self, on_change, on_change_data);
  return self;
}

void TestSimpleArrays_NestedParams_Params_destroy(
    TestSimpleArrays_NestedParams_Params* self) {
  TestSimpleArrays_NestedParams_Params_deinit(self);
  IOTA_FREE(self);
}

void TestSimpleArrays_NestedParams_Params_init(
    TestSimpleArrays_NestedParams_Params* self,
    TestSimpleArrays_NestedParams_Params_OnChange on_change,
    void* on_change_data) {
  *self = (TestSimpleArrays_NestedParams_Params){
      .data_ = (TestSimpleArrays_NestedParams_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_one_data_ = TestSimpleArrays_NestedParams_Params_set_one_data_,
      .del_one_data_ = TestSimpleArrays_NestedParams_Params_del_one_data_,
      .set_data_list_ = TestSimpleArrays_NestedParams_Params_set_data_list_,
      .del_data_list_ = TestSimpleArrays_NestedParams_Params_del_data_list_,
  };

  self->data_.one_data = &self->data_.store_one_data;
  TestSimpleArrays_SomeData_init(
      self->data_.one_data,
      TestSimpleArrays_NestedParams_Params_on_one_data_change_, self);
  self->data_.data_list = &self->data_.store_data_list;
  TestSimpleArrays_SomeData_Array_init(
      self->data_.data_list,
      TestSimpleArrays_NestedParams_Params_on_data_list_change_, self);
}

void TestSimpleArrays_NestedParams_Params_deinit(
    TestSimpleArrays_NestedParams_Params* self) {
  TestSimpleArrays_SomeData_deinit(self->data_.one_data);
  TestSimpleArrays_SomeData_Array_resize(self->data_.data_list, 0);
}

void TestSimpleArrays_NestedParams_Results_on_change_(
    TestSimpleArrays_NestedParams_Results* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool TestSimpleArrays_NestedParams_Results_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus TestSimpleArrays_NestedParams_Results_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus TestSimpleArrays_NestedParams_Results_to_json(
    const TestSimpleArrays_NestedParams_Results* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      TestSimpleArrays_NestedParams_Results_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus TestSimpleArrays_NestedParams_Results_update_from_json(
    TestSimpleArrays_NestedParams_Results* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return TestSimpleArrays_NestedParams_Results_json_decode_callback(
      &json_context, 0, self);
}

TestSimpleArrays_NestedParams_Results*
TestSimpleArrays_NestedParams_Results_create(
    TestSimpleArrays_NestedParams_Results_OnChange on_change,
    void* on_change_data) {
  TestSimpleArrays_NestedParams_Results* self =
      IOTA_ALLOC(sizeof(TestSimpleArrays_NestedParams_Results));
  TestSimpleArrays_NestedParams_Results_init(self, on_change, on_change_data);
  return self;
}

void TestSimpleArrays_NestedParams_Results_destroy(
    TestSimpleArrays_NestedParams_Results* self) {
  TestSimpleArrays_NestedParams_Results_deinit(self);
  IOTA_FREE(self);
}

void TestSimpleArrays_NestedParams_Results_init(
    TestSimpleArrays_NestedParams_Results* self,
    TestSimpleArrays_NestedParams_Results_OnChange on_change,
    void* on_change_data) {
  *self = (TestSimpleArrays_NestedParams_Results){
      .data_ = (TestSimpleArrays_NestedParams_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void TestSimpleArrays_NestedParams_Results_deinit(
    TestSimpleArrays_NestedParams_Results* self) {}

void TestSimpleArrays_State_on_change_(TestSimpleArrays_State* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool TestSimpleArrays_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const TestSimpleArrays_State* self = (const TestSimpleArrays_State*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_one_data) {
    pair = iota_json_object_pair(
        "oneData", iota_json_object_callback(
                       TestSimpleArrays_SomeData_json_encode_callback,
                       self->data_.one_data));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_data_list) {
    pair = iota_json_object_pair(
        "dataList", iota_json_array_callback(
                        TestSimpleArrays_SomeData_Array_json_encode_callback,
                        self->data_.data_list));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus TestSimpleArrays_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  TestSimpleArrays_State* self = (TestSimpleArrays_State*)data;

  IotaField config_params_table[] = {
      iota_field_decode_callback("oneData",
                                 TestSimpleArrays_SomeData_json_decode_callback,
                                 self->data_.one_data, kIotaFieldOptional),

      iota_field_array_decode_callback(
          "dataList", TestSimpleArrays_SomeData_Array_json_decode_callback,
          self->data_.data_list, kIotaFieldOptional),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_one_data = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_data_list = true;
  }

  return status;
}

IotaStatus TestSimpleArrays_State_to_json(const TestSimpleArrays_State* self,
                                          IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      TestSimpleArrays_State_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus TestSimpleArrays_State_update_from_json(
    TestSimpleArrays_State* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return TestSimpleArrays_State_json_decode_callback(&json_context, 0, self);
}

void TestSimpleArrays_State_set_one_data_(TestSimpleArrays_State* self) {
  if (!self->data_.has_one_data) {
    self->data_.has_one_data = 1;
    TestSimpleArrays_State_on_change_(self);
  }
}

void TestSimpleArrays_State_del_one_data_(TestSimpleArrays_State* self) {
  if (!self->data_.has_one_data) {
    return;
  }

  self->data_.has_one_data = 0;
  self->data_.store_one_data.data_ = (TestSimpleArrays_SomeData_Data){};
  TestSimpleArrays_State_on_change_(self);
}

void TestSimpleArrays_State_on_one_data_change_(
    TestSimpleArrays_SomeData* nested_map,
    void* data) {
  TestSimpleArrays_State* outer_map = data;
  outer_map->data_.has_one_data = 1;
  TestSimpleArrays_State_on_change_(outer_map);
}

void TestSimpleArrays_State_set_data_list_(TestSimpleArrays_State* self) {
  if (!self->data_.has_data_list) {
    self->data_.has_data_list = 1;
    TestSimpleArrays_State_on_change_(self);
  }
}

void TestSimpleArrays_State_del_data_list_(TestSimpleArrays_State* self) {
  if (!self->data_.has_data_list) {
    return;
  }

  self->data_.has_data_list = 0;
  for (uint32_t i = 0; i < self->data_.data_list->count; i++) {
    self->data_.store_data_list.items[i]->data_ =
        (TestSimpleArrays_SomeData_Data){};
  }
  TestSimpleArrays_State_on_change_(self);
}

void TestSimpleArrays_State_on_data_list_change_(
    TestSimpleArrays_SomeData_Array* nested_array,
    void* data) {
  TestSimpleArrays_State* outer_map = data;
  outer_map->data_.has_data_list = (nested_array->count > 0);
  TestSimpleArrays_State_on_change_(outer_map);
}

TestSimpleArrays_State* TestSimpleArrays_State_create(
    TestSimpleArrays_State_OnChange on_change,
    void* on_change_data) {
  TestSimpleArrays_State* self = IOTA_ALLOC(sizeof(TestSimpleArrays_State));
  TestSimpleArrays_State_init(self, on_change, on_change_data);
  return self;
}

void TestSimpleArrays_State_destroy(TestSimpleArrays_State* self) {
  TestSimpleArrays_State_deinit(self);
  IOTA_FREE(self);
}

void TestSimpleArrays_State_init(TestSimpleArrays_State* self,
                                 TestSimpleArrays_State_OnChange on_change,
                                 void* on_change_data) {
  *self = (TestSimpleArrays_State){
      .data_ = (TestSimpleArrays_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_one_data_ = TestSimpleArrays_State_set_one_data_,
      .del_one_data_ = TestSimpleArrays_State_del_one_data_,
      .set_data_list_ = TestSimpleArrays_State_set_data_list_,
      .del_data_list_ = TestSimpleArrays_State_del_data_list_,
  };

  self->data_.one_data = &self->data_.store_one_data;
  TestSimpleArrays_SomeData_init(
      self->data_.one_data, TestSimpleArrays_State_on_one_data_change_, self);
  self->data_.data_list = &self->data_.store_data_list;
  TestSimpleArrays_SomeData_Array_init(
      self->data_.data_list, TestSimpleArrays_State_on_data_list_change_, self);
}

void TestSimpleArrays_State_deinit(TestSimpleArrays_State* self) {
  TestSimpleArrays_SomeData_deinit(self->data_.one_data);
  TestSimpleArrays_SomeData_Array_resize(self->data_.data_list, 0);
}
