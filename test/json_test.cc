// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/command.h"
#include "iota/brightness_trait.h"
#include "iota/on_off_trait.h"

#include <string.h>

#include "gtest/gtest.h"
#include "test/buffer_util.h"

const char* kOnOffJsonCommandString =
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
  "state": "done",
  "creationTimeMs": "1460571993849",
  "expirationTimeMs": "1460572293849",
  "expirationTimeoutMs": "300000"
}
)'";

const char* kBrightnessJsonCommandString =
    R"'(
{
  "kind": "weave#command",
  "id":
  "ab3e7e5c-ede6-8980-d437-06c1746644227eb4e3e5-9123-dc01-5976-6f62591d6574",
  "deviceId": "c63a1a1f-8ad1-8b33-9362-5986330024d9",
  "creatorEmail": "boaty@mcboatface.uk",
  "component": "light",
  "name": "brightness.setConfig",
  "parameters": {
    "brightness": 0.5
  },
  "state": "queued",
  "creationTimeMs": "1461103563467",
  "expirationTimeMs": "1461103863467",
  "expirationTimeoutMs": "300000"
}
)'";

TEST(IotaJsonCommandTest, ParseCommandOnOff) {
  IotaJsonCommand_ iotaCommand;

  IotaConstBuffer json_buf = iota_const_buffer(
      (const uint8_t*)kOnOffJsonCommandString, strlen(kOnOffJsonCommandString));

  ASSERT_EQ(0, iota_parse_json_command_(&json_buf, &iotaCommand));
  EXPECT_EQ("light", testing::ToString(iotaCommand.component_));
  EXPECT_EQ("onOff", testing::ToString(iotaCommand.trait_));
  EXPECT_EQ("setConfig", testing::ToString(iotaCommand.command_));

  // Check the type.
  // Should add a level of dump inspection... (a print function ptr for
  // commands...)
  OnOff_SetConfig* config = (OnOff_SetConfig*)iotaCommand.parameters;

  EXPECT_EQ(ON, config->state);

  iota_json_command_destroy_(&iotaCommand);
}

TEST(IotaJsonCommandTest, ParseCommandBrightness) {
  IotaJsonCommand_ iotaCommand;

  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)kBrightnessJsonCommandString,
                        strlen(kBrightnessJsonCommandString));

  ASSERT_EQ(0, iota_parse_json_command_(&json_buf, &iotaCommand));
  EXPECT_EQ("light", testing::ToString(iotaCommand.component_));
  EXPECT_EQ("brightness", testing::ToString(iotaCommand.trait_));
  EXPECT_EQ("setConfig", testing::ToString(iotaCommand.command_));

  // Check the type.
  // Should add a level of dump inspection... (a print function ptr for
  // commands...)
  Brightness_SetConfig* config = (Brightness_SetConfig*)iotaCommand.parameters;

  EXPECT_FLOAT_EQ(0.5, config->brightness);

  iota_json_command_destroy_(&iotaCommand);
}

TEST(IotaJsonCommandTest, ParseTrait) {
  IotaConstBuffer trait_command;
  IotaConstBuffer trait;
  IotaConstBuffer command;

  iota_const_buffer_init(&trait_command, (const uint8_t*)"a.b", 3);

  ASSERT_TRUE(iota_parse_trait_command_name_(&trait_command, &trait, &command));
  EXPECT_STREQ("a", testing::ToString(trait).c_str());
  EXPECT_STREQ("b", testing::ToString(command).c_str());

  iota_const_buffer_init(&trait_command, (const uint8_t*)".ab", 3);
  ASSERT_FALSE(iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"ba.", 3);
  ASSERT_FALSE(iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"", 0);
  ASSERT_FALSE(iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"no dot for you!", 15);
  ASSERT_FALSE(iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"too.many.dots", 13);
  ASSERT_FALSE(iota_parse_trait_command_name_(&trait_command, &trait, &command));
}
