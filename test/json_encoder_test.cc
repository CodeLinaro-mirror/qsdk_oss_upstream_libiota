// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "src/json_encoder.h"
#include "test/buffer_util.h"

TEST(JsonEncoder, StringValue) {
  uint8_t bytes[256];
  IotaBuffer buf = iota_buffer(bytes, 0, sizeof(bytes));

  const char kString[] = "1234";
  IotaJsonValue str_value = iota_json_string(kString);

  ASSERT_TRUE(iota_json_encode_value(&str_value, &buf));
  std::string expected = R"'("1234")'";
  EXPECT_EQ(expected, ::testing::ToString(buf));

  for (size_t i = 0; i < expected.size() - 1; ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    ASSERT_FALSE(iota_json_encode_value(&str_value, &small_buf));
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
  EXPECT_EQ(expected, ::testing::ToString(buf));

  for (size_t i = 0; i < expected.size() - 1; ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    ASSERT_FALSE(iota_json_encode_object(&object, &small_buf));
  }
}

static bool empty_callback_success_(IotaJsonObjectCallbackContext* context,
                                    void* data) {
  return true;
}

static bool empty_callback_fail_(IotaJsonObjectCallbackContext* context,
                                 void* data) {
  return false;
}

TEST(JsonEncoder, EmptyCallback) {
  IotaJsonValue success_val =
      iota_json_object_callback(empty_callback_success_, nullptr);

  uint8_t bytes[16];
  IotaBuffer buf = iota_buffer(bytes, 0, sizeof(bytes));

  EXPECT_TRUE(iota_json_encode_value(&success_val, &buf));
  EXPECT_EQ("{}", testing::ToString(buf));

  iota_buffer_reset(&buf);
  IotaJsonValue fail_val =
      iota_json_object_callback(empty_callback_fail_, nullptr);
  EXPECT_FALSE(iota_json_encode_value(&fail_val, &buf));
}

static bool object_callback_(IotaJsonObjectCallbackContext* context,
                             void* data) {
  IotaJsonValue* value_ptr = reinterpret_cast<IotaJsonValue*>(data);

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

  EXPECT_EQ(expected, testing::ToString(buf));

  // Should fail for buffers smaller than the expected length.
  for (size_t i = 0; i < expected.size(); ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    EXPECT_FALSE(iota_json_encode_value(&callback_val, &small_buf));
  }
}
