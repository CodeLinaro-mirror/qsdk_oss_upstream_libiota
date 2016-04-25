// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/command.h"
#include "iota/trait/brightness.h"
#include "iota/trait/onoff.h"

#include <string.h>

#include "gtest/gtest.h"
#include "test/buffer_util.h"

using ::iota::testing::ToString;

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

TEST(IotaJsonCommandTest, ParseTrait) {
  IotaConstBuffer trait_command;
  IotaConstBuffer trait;
  IotaConstBuffer command;

  iota_const_buffer_init(&trait_command, (const uint8_t*)"a.b", 3);

  ASSERT_EQ(kIotaStatusSuccess,
            iota_parse_trait_command_name_(&trait_command, &trait, &command));
  EXPECT_STREQ("a", ToString(trait).c_str());
  EXPECT_STREQ("b", ToString(command).c_str());

  iota_const_buffer_init(&trait_command, (const uint8_t*)".ab", 3);
  EXPECT_EQ(kIotaStatusJsonParserInvalidCommand,
            iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"ba.", 3);
  EXPECT_EQ(kIotaStatusJsonParserInvalidCommand,
            iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"", 0);
  EXPECT_EQ(kIotaStatusJsonParserInvalidCommand,
            iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"no dot for you!", 15);
  EXPECT_EQ(kIotaStatusJsonParserInvalidCommand,
            iota_parse_trait_command_name_(&trait_command, &trait, &command));

  iota_const_buffer_init(&trait_command, (const uint8_t*)"too.many.dots", 13);
  EXPECT_EQ(kIotaStatusJsonParserInvalidCommand,
            iota_parse_trait_command_name_(&trait_command, &trait, &command));
}

TEST(IotaJsonCommandTest, ParseCommandOnOff) {
  IotaJsonCommand_ iota_command;

  IotaField command_table[] = {
      iota_field_byte_array("component", &iota_command.component_,
                            kIotaFieldOptional),
      iota_field_byte_array("name", &iota_command.trait_command_,
                            kIotaFieldOptional),
      iota_field_index("parameters", &iota_command.parameters_index),
  };
  const size_t command_table_size =
      sizeof(command_table) / sizeof(command_table[0]);

  IotaConstBuffer json_buf = iota_const_buffer(
      (const uint8_t*)kOnOffJsonCommandString, strlen(kOnOffJsonCommandString));

  IotaJsonContext cmd_ctx;
  iota_tokenize_json(&cmd_ctx, &json_buf);

  ASSERT_EQ(kIotaStatusSuccess,
            iota_scan_json(&cmd_ctx, command_table, command_table_size, 0));
  EXPECT_EQ("light", ToString(iota_command.component_));
  EXPECT_EQ("onOff.setConfig", ToString(iota_command.trait_command_));
  ASSERT_EQ(kIotaStatusSuccess, iota_set_trait_and_command(&iota_command));
  EXPECT_EQ("onOff", ToString(iota_command.trait_));
  EXPECT_EQ("setConfig", ToString(iota_command.command_));

  ASSERT_EQ(14, iota_command.parameters_index);

  OnOff_SetConfig config;
  IotaField config_params_table[] = {
      iota_field_enum("state", &config.state, kIotaFieldRequired,
                      kOnOffStateTable, kOnOffStateTableSize),
  };
  const size_t config_params_table_size =
      sizeof(config_params_table) / sizeof(config_params_table[0]);

  ASSERT_EQ(
      0, iota_scan_json(&cmd_ctx, config_params_table, config_params_table_size,
                        iota_command.parameters_index));
  EXPECT_EQ(ON_OFF_STATE_ON, config.state);
}

TEST(IotaJsonCommandTest, ParseCommandBrightness) {
  IotaJsonCommand_ iota_command;

  IotaField command_table[] = {
      iota_field_byte_array("component", &iota_command.component_,
                            kIotaFieldOptional),
      iota_field_byte_array("name", &iota_command.trait_command_,
                            kIotaFieldOptional),
      iota_field_index("parameters", &iota_command.parameters_index),
  };
  const size_t command_table_size =
      sizeof(command_table) / sizeof(command_table[0]);

  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)kBrightnessJsonCommandString,
                        strlen(kBrightnessJsonCommandString));

  IotaJsonContext cmd_ctx;
  iota_tokenize_json(&cmd_ctx, &json_buf);

  ASSERT_EQ(kIotaStatusSuccess,
            iota_scan_json(&cmd_ctx, command_table, command_table_size, 0));
  EXPECT_EQ("light", ToString(iota_command.component_));
  EXPECT_EQ("brightness.setConfig", ToString(iota_command.trait_command_));
  ASSERT_EQ(kIotaStatusSuccess, iota_set_trait_and_command(&iota_command));
  EXPECT_EQ("brightness", ToString(iota_command.trait_));
  EXPECT_EQ("setConfig", ToString(iota_command.command_));

  ASSERT_EQ(14, iota_command.parameters_index);

  Brightness_SetConfig brightness_config;
  IotaField brightness_params_table[] = {
      iota_field_float("brightness", &brightness_config.brightness,
                       kIotaFieldRequired, 0, 1),
  };
  const size_t brightness_params_table_size =
      sizeof(brightness_params_table) / sizeof(brightness_params_table[0]);

  ASSERT_EQ(0, iota_scan_json(&cmd_ctx, brightness_params_table,
                              brightness_params_table_size,
                              iota_command.parameters_index));

  EXPECT_FLOAT_EQ(0.5, brightness_config.brightness);
}
