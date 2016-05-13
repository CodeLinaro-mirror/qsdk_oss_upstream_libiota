// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string.h>

#include "src/trait/command_context.h"
#include "gtest/gtest.h"
#include "test/buffer_util.h"

namespace iota {
namespace testing {
namespace {

static const char* kOnOffJsonCommandString =
    R"'(
{
  "kind": "weave#command",
  "id":
  "ab3e7e5c-ede6-8980-d437-06c1746644227eb4e3e5-9123-dc01-5976-6f62591d6574",
  "deviceId": "c63a1a1f-8ad1-8b33-9362-5986330024d9",
  "creatorEmail": "boaty@mcboatface.uk",
  "component": "light",
  "name": "onOff.setConfig",
  "parameters": {
    "state": "on"
  },
  "state": "queued",
  "creationTimeMs": "1460571993849",
  "expirationTimeMs": "1460572293849",
  "expirationTimeoutMs": "300000"
}
)'";

TEST(IotaTraitCommandContextTest, ParseCommand) {
  IotaTraitCommandContext ctx;

  TestBuffer cmd_buf(kOnOffJsonCommandString);
  ASSERT_EQ(kIotaStatusSuccess,
            iota_trait_command_context_parse_json(&ctx, &cmd_buf.const_buf()));

  EXPECT_EQ(
      "ab3e7e5c-ede6-8980-d437-06c1746644227eb4e3e5-9123-dc01-5976-"
      "6f62591d6574",
      ToString(ctx.command_id));
  EXPECT_EQ("light", ToString(ctx.component_name));
  EXPECT_EQ("onOff.setConfig", ToString(ctx.command_name));
  EXPECT_EQ(14, ctx.parameter_index);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
