// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "src/json_encoder.h"
#include "test/buffer_util.h"

using ::iota::testing::ToString;
using ::iota::testing::TestBuffer;

TEST(JsonEncoder, BooleanValue) {
  TestBuffer result;

  // test for true
  IotaJsonValue bool_value = iota_json_boolean(true);
  EXPECT_TRUE(bool_value.boolean);
  EXPECT_EQ(kIotaJsonTypeBoolean, bool_value.type);

  EXPECT_TRUE(iota_json_encode_value(&bool_value, &result.buf()));
  std::string expected = "true";
  EXPECT_EQ(expected, result.ToString());

  // test for false
  bool_value = iota_json_boolean(false);
  EXPECT_FALSE(bool_value.boolean);
  EXPECT_EQ(kIotaJsonTypeBoolean, bool_value.type);

  result.reset();
  EXPECT_TRUE(iota_json_encode_value(&bool_value, &result.buf()));
  expected = "false";
  EXPECT_EQ(expected, result.ToString());
}

TEST(JsonEncoder, StringValue) {
  TestBuffer result;

  const char kString[] = "1234";
  IotaJsonValue str_value = iota_json_string(kString);

  ASSERT_TRUE(iota_json_encode_value(&str_value, &result.buf()));
  std::string expected = R"'("1234")'";
  EXPECT_EQ(expected, result.ToString());

  for (size_t i = 0; i < expected.size() - 1; ++i) {
    TestBuffer small_result(i);
    ASSERT_FALSE(iota_json_encode_value(&str_value, &small_result.buf()));
  }
}

TEST(JsonEncoder, ArrayValue) {
  IotaJsonValue values[] = {
      iota_json_string("1234"), iota_json_string("5678"),
  };

  IotaJsonValue array_value =
      iota_json_array(values, iota_json_array_count(sizeof(values)));

  TestBuffer result;
  ASSERT_TRUE(iota_json_encode_value(&array_value, &result.buf()));

  std::string expected = R"'(["1234","5678"])'";
  EXPECT_EQ(expected, result.ToString());

  for (size_t i = 0; i < expected.size(); ++i) {
    TestBuffer small_result(i);
    ASSERT_FALSE(iota_json_encode_value(&array_value, &small_result.buf()));
  }
}

static bool empty_array_success_(IotaJsonArrayCallbackContext* context,
                                 const void* data) {
  return true;
}

static bool empty_array_fail_(IotaJsonArrayCallbackContext* context,
                              const void* data) {
  return false;
}

TEST(JsonEncoder, ArrayCallbackEmpty) {
  TestBuffer result;
  IotaJsonValue array_success =
      iota_json_array_callback(empty_array_success_, nullptr);
  ASSERT_TRUE(iota_json_encode_value(&array_success, &result.buf()));
  EXPECT_EQ("[]", result.ToString());

  IotaJsonValue array_fail =
      iota_json_array_callback(empty_array_fail_, nullptr);
  result.reset();
  ASSERT_FALSE(iota_json_encode_value(&array_fail, &result.buf()));
}

static bool array_callback_(IotaJsonArrayCallbackContext* context,
                            const void* data) {
  const IotaJsonValue* value = reinterpret_cast<const IotaJsonValue*>(data);

  return iota_json_array_callback_append(context, value) &&
         iota_json_array_callback_append(context, value);
}

TEST(JsonEncoder, ArrayCallback) {
  uint8_t bytes[64];
  IotaBuffer buf = iota_buffer(bytes, 0, sizeof(bytes));

  IotaJsonValue val = iota_json_string("v");
  IotaJsonValue array_value = iota_json_array_callback(
      array_callback_, reinterpret_cast<const void*>(&val));

  ASSERT_TRUE(iota_json_encode_value(&array_value, &buf));

  std::string expected = R"'(["v","v"])'";
  EXPECT_EQ(expected, ToString(buf));

  for (size_t i = 0; i < expected.size(); ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    ASSERT_FALSE(iota_json_encode_value(&array_value, &small_buf));
  }
}

TEST(JsonEncoder, ObjectPair) {
  uint8_t bytes[256];
  IotaBuffer buf = iota_buffer(bytes, 0, sizeof(bytes));

  const char kKey1[] = "key1";
  const char kValue1[] = "value1";

  const char kKey2[] = "key2";
  const char kValue2[] = "value2";

  IotaJsonObjectPair values[] = {
      iota_json_object_pair(kKey1, iota_json_string(kValue1)),
      iota_json_object_pair(kKey2, iota_json_string(kValue2)),
  };

  IotaJsonObject object =
      iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

  ASSERT_TRUE(iota_json_encode_object(&object, &buf));

  std::string expected = R"'({"key1":"value1","key2":"value2"})'";
  EXPECT_EQ(expected, ToString(buf));

  for (size_t i = 0; i < expected.size() - 1; ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    ASSERT_FALSE(iota_json_encode_object(&object, &small_buf));
  }
}

static bool empty_callback_success_(IotaJsonObjectCallbackContext* context,
                                    const void* data) {
  return true;
}

static bool empty_callback_fail_(IotaJsonObjectCallbackContext* context,
                                 const void* data) {
  return false;
}

TEST(JsonEncoder, EmptyCallback) {
  IotaJsonValue success_val =
      iota_json_object_callback(empty_callback_success_, nullptr);

  uint8_t bytes[16];
  IotaBuffer buf = iota_buffer(bytes, 0, sizeof(bytes));

  EXPECT_TRUE(iota_json_encode_value(&success_val, &buf));
  EXPECT_EQ("{}", ToString(buf));

  iota_buffer_reset(&buf);
  IotaJsonValue fail_val =
      iota_json_object_callback(empty_callback_fail_, nullptr);
  EXPECT_FALSE(iota_json_encode_value(&fail_val, &buf));
}

static bool object_callback_(IotaJsonObjectCallbackContext* context,
                             const void* data) {
  const IotaJsonValue* value_ptr = reinterpret_cast<const IotaJsonValue*>(data);

  IotaJsonObjectPair pair_one = iota_json_object_pair("one", *value_ptr);
  IotaJsonObjectPair pair_two = iota_json_object_pair("two", *value_ptr);

  return iota_json_object_callback_append(context, &pair_one) &&
         iota_json_object_callback_append(context, &pair_two);
}

TEST(JsonEncoder, ObjectCallback) {
  IotaJsonValue map_value = iota_json_string("a_value");

  uint8_t bytes[64];
  IotaBuffer buf = iota_buffer(bytes, 0, sizeof(bytes));

  IotaJsonValue callback_val =
      iota_json_object_callback(object_callback_, &map_value);
  EXPECT_TRUE(iota_json_encode_value(&callback_val, &buf));
  std::string expected = R"'({"one":"a_value","two":"a_value"})'";

  EXPECT_EQ(expected, ToString(buf));

  // Should fail for buffers smaller than the expected length.
  for (size_t i = 0; i < expected.size(); ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    EXPECT_FALSE(iota_json_encode_value(&callback_val, &small_buf));
  }
}

TEST(JsonEncoder, RawValue) {
  TestBuffer result;

  const char kRawValue[] = R"'({"one":2})'";

  IotaJsonValue raw_value = iota_json_raw(kRawValue);
  EXPECT_TRUE(iota_json_encode_value(&raw_value, &result.buf()));

  EXPECT_EQ(kRawValue, result.ToString());
}
