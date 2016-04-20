// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "iota/const_buffer.h"

TEST(ConstBufferTest, Init) {
  const uint8_t const_bytes[] = {0x01, 0x02, 0x03, 0x04};
  IotaConstBuffer const_buffer =
      iota_const_buffer(&const_bytes[0], sizeof(const_bytes));

  const uint8_t* ret_bytes;
  size_t ret_length;
  iota_const_buffer_get_bytes(&const_buffer, &ret_bytes, &ret_length);

  ASSERT_EQ(&const_bytes[0], ret_bytes);
  ASSERT_EQ(sizeof(const_bytes), ret_length);
}

TEST(ConstBufferTest, FromBuffer) {
  uint8_t bytes[10];
  memset(bytes, 'a', sizeof(bytes) / 2);
  IotaBuffer buffer = iota_buffer(&bytes[0], sizeof(bytes) / 2, sizeof(bytes));

  IotaConstBuffer const_buffer = iota_const_buffer_from_buffer(&buffer);
  const uint8_t* const_bytes;
  size_t const_length;

  iota_const_buffer_get_bytes(&const_buffer, &const_bytes, &const_length);
  EXPECT_EQ(&bytes[0], &const_bytes[0]);
  EXPECT_EQ(sizeof(bytes) / 2, const_length);
}

TEST(ConstBufferTest, Slice) {
  IotaConstBuffer base = iota_const_buffer_from_str("012345");

  IotaConstBuffer slice0_1 = iota_const_buffer_slice(&base, 0, 1);
  EXPECT_EQ(0, iota_const_buffer_strcmp(&slice0_1, "0"));

  IotaConstBuffer slice5_1 = iota_const_buffer_slice(&base, 5, 1);
  EXPECT_EQ(0, iota_const_buffer_strcmp(&slice5_1, "5"));

  IotaConstBuffer slice2_3 = iota_const_buffer_slice(&base, 2, 3);
  EXPECT_EQ(0, iota_const_buffer_strcmp(&slice2_3, "234"));
}

TEST(ConstBufferTest, CtorAssertions) {
  IotaConstBuffer const_buffer = {};
  EXPECT_DEATH(iota_const_buffer_init(&const_buffer, NULL, 1), "");
}

TEST(ConstBufferTest, NullBuffer) {
  {
    IotaConstBuffer const_buffer = {};
    EXPECT_EQ(iota_const_buffer_is_null(&const_buffer), true);
  }

  {
    IotaConstBuffer const_buffer = iota_const_buffer(NULL, 0);
    EXPECT_EQ(iota_const_buffer_is_null(&const_buffer), true);
  }

  {
    IotaConstBuffer const_buffer = {};
    iota_const_buffer_init(&const_buffer, NULL, 0);
    EXPECT_EQ(iota_const_buffer_is_null(&const_buffer), true);
  }
}

TEST(ConstBufferTest, StrCmp) {
  IotaConstBuffer base_buf = iota_const_buffer_from_str("hello");

  EXPECT_LT(0, iota_const_buffer_strcmp(&base_buf, "hellothere"));
  EXPECT_GT(0, iota_const_buffer_strcmp(&base_buf, "h"));
  EXPECT_EQ(0, iota_const_buffer_strcmp(&base_buf, "hello"));

  EXPECT_NE(0, iota_const_buffer_strcmp(&base_buf, "jello"));
}

TEST(ConstBufferTest, StrCmpNull) {
  IotaConstBuffer null_buf = {};

  EXPECT_EQ(0, iota_const_buffer_strcmp(&null_buf, ""));
  EXPECT_NE(0, iota_const_buffer_strcmp(&null_buf, "hi"));
}
