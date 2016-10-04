/*
 * Copyright 2016 Google Inc.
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

#include <string.h>

#include "src/schema/command_context.h"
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
