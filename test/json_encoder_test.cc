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
  std::string expected = "\"1234\"";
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

  std::string expected = "{\"key1\":\"value1\",\"key2\":\"value2\"}";
  EXPECT_EQ(expected, ::testing::ToString(buf));

  for (size_t i = 0; i < expected.size() - 1; ++i) {
    IotaBuffer small_buf = iota_buffer(bytes, 0, i);
    ASSERT_FALSE(iota_json_encode_object(&object, &small_buf));
  }
}
