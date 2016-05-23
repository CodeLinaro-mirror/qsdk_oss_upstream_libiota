// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "iota/json_parser.h"
#include "test/buffer_util.h"

namespace iota {
namespace testing {
namespace {

TEST(JsonParserTest, InvalidJson) {
  TestBuffer invalid_json("{:)");
  IotaJsonContext ctx;

  EXPECT_NE(kIotaStatusSuccess,
            iota_tokenize_json(&ctx, &invalid_json.const_buf()));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
