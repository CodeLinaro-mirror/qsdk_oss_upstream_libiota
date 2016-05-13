// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/gen/goog_brightness.h"

#include "iota/json_parser.h"

#include "gtest/gtest.h"

extern "C" {

// Declaration into the goog_brightess.c implementation.
IotaStatus GoogBrightness_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogBrightness_SetConfig_Params* obj);

}  // extern "C"

IotaStatus get_brightness_config(const char* json_str,
                                 GoogBrightness_SetConfig_Params* params) {
  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)json_str, strlen(json_str));

  IotaJsonContext json_ctx;
  IotaStatus status = iota_tokenize_json(&json_ctx, &json_buf);

  if (!iota_status_is_success(status)) {
    return status;
  }

  return GoogBrightness_SetConfig_Params_jsmn_decode_(&json_ctx, 0, params);
}

namespace iota {
namespace testing {
namespace {

TEST(GoogBrightnessTest, ParseBrightness_Zero) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_brightness_config(R"'({ "brightness": 0 })'", &config));
  EXPECT_FLOAT_EQ(0, config.brightness);
}

TEST(GoogBrightnessTest, ParseBrightness_One) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_brightness_config(R"'({ "brightness": 1 })'", &config));
  EXPECT_FLOAT_EQ(1, config.brightness);
}

TEST(GoogBrightnessTest, ParseBrightness_Half) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_brightness_config(R"'({ "brightness": 0.5 })'", &config));
  EXPECT_FLOAT_EQ(0.5, config.brightness);
}

TEST(GoogBrightnessTest, ParseBrightness_Two) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusJsonParserRangeViolation,
            get_brightness_config(R"'({ "brightness": 2 })'", &config));
}

TEST(GoogBrightnessTest, ParseBrightness_Negative) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusJsonParserRangeViolation,
            get_brightness_config(R"'({ "brightness": -0.5 })'", &config));
}

TEST(GoogBrightnessTest, ParseBrightness_InvalidEnumValue) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedType,
            get_brightness_config(R"'({ "brightness": "foobar" })'", &config));
}

TEST(GoogBrightnessTest, ParseBrightness_UnknownParameter) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusMissingRequiredKey,
            get_brightness_config(R"'({ "snafu": 0.5 })'", &config));
}

TEST(GoogBrightnessTest, ParseBrightness_ExtraneousUnknownParameter) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_brightness_config(R"'({ "snafu": 0.5, "brightness": .75, })'",
                                  &config));
  EXPECT_FLOAT_EQ(0.75, config.brightness);
}

TEST(GoogBrightnessTest, ParseBrightness_EmptyInput) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusMissingRequiredKey,
            get_brightness_config(R"'({ })'", &config));
}

TEST(GoogBrightnessTest, ParseBrightness_Superposition) {
  GoogBrightness_SetConfig_Params config;
  ASSERT_EQ(kIotaStatusDuplicateKeyFound,
            get_brightness_config(
                R"'({ "brightness": 0.0, "brightness": 1.0 })'", &config));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
