// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "iota/http_util.h"
#include "test/buffer_util.h"

using ::iota::testing::ToString;

TEST(HttpUtil, FormEncodingSingle) {
  IotaHttpFormValue values[] = {
      iota_http_form_value("name1", "value1"),
  };

  uint8_t form_bytes[128];
  IotaBuffer form_buf = iota_buffer(form_bytes, 0, sizeof(form_bytes));

  ASSERT_TRUE(iota_http_form_encode(
      values, iota_http_form_value_count(sizeof(values)), &form_buf));

  EXPECT_EQ(R"'(name1=value1)'", ToString(form_buf));
}

TEST(HttpUtil, FormEncodingMultiple) {
  IotaHttpFormValue values[] = {
      iota_http_form_value("name1", "value1"),
      iota_http_form_value("name2", "value2"),
  };

  uint8_t form_bytes[128];
  IotaBuffer form_buf = iota_buffer(form_bytes, 0, sizeof(form_bytes));

  ASSERT_TRUE(iota_http_form_encode(
      values, iota_http_form_value_count(sizeof(values)), &form_buf));

  EXPECT_EQ(R"'(name1=value1&name2=value2)'", ToString(form_buf));
}
