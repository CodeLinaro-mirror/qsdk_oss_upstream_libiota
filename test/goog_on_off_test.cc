// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/gen/goog_on_off.h"

#include "iota/json_parser.h"

#include "goog_on_off_test_helper.h"
#include "gtest/gtest.h"

IotaStatus get_on_off_config(const char* json_str,
                             GoogOnOff_SetConfig_Params* params) {
  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)json_str, strlen(json_str));

  IotaJsonContext json_ctx;
  IotaStatus status = iota_tokenize_json(&json_ctx, &json_buf);

  if (!iota_status_is_success(status)) {
    return status;
  }

  int parent_token = 0;

  return GoogOnOff_SetConfig_Params_jsmn_decode_(
      &json_ctx, parent_token, params);
}

TEST(GoogOnOffTest, ParseState_ON) {
  GoogOnOff_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_on_off_config(R"'({ "state": "on" })'", &config));
  ASSERT_EQ(GoogOnOff_ON_OFF_STATE_ON, config.state);
}

TEST(GoogOnOffTest, ParseState_OFF) {
  GoogOnOff_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_on_off_config(R"'({ "state": "off" })'", &config));
  ASSERT_EQ(GoogOnOff_ON_OFF_STATE_OFF, config.state);
}

TEST(GoogOnOffTest, ParseState_Empty) {
  GoogOnOff_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusMissingRequiredKey,
            get_on_off_config(R"'({ })'", &config));
}

TEST(GoogOnOffTest, ParseState_Garbage) {
  GoogOnOff_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedValue,
            get_on_off_config(R"'({ "state": "foobar" })'", &config));
}

TEST(GoogOnOffTest, ParseState_WrongType) {
  GoogOnOff_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedType,
            get_on_off_config(R"'({ "state": 1 })'", &config));
}
