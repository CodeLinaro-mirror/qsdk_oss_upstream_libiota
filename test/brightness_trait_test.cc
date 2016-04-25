#include "iota/command.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/trait/brightness.h"

#include <string.h>

#include "gtest/gtest.h"

IotaStatus getBrightnessConfig(const char* params,
                               Brightness_SetConfig* config) {
  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)params, strlen(params));

  IotaJsonContext cmd_ctx;
  iota_tokenize_json(&cmd_ctx, &json_buf);

  IotaField brightness_params_table[] = {
      iota_field_float("brightness", &config->brightness, kIotaFieldRequired, 0,
                       1),
  };
  const size_t brightness_params_table_size =
      sizeof(brightness_params_table) / sizeof(brightness_params_table[0]);

  return iota_scan_json(&cmd_ctx, brightness_params_table,
                        brightness_params_table_size, 0);
}

TEST(BrightnessTraitTest, ParseBrightness_Zero) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusSuccess,
            getBrightnessConfig(R"'({ "brightness": 0 })'", &config));
  EXPECT_FLOAT_EQ(0, config.brightness);
}

TEST(BrightnessTraitTest, ParseBrightness_One) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusSuccess,
            getBrightnessConfig(R"'({ "brightness": 1 })'", &config));
  EXPECT_FLOAT_EQ(1, config.brightness);
}

TEST(BrightnessTraitTest, ParseBrightness_Half) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusSuccess,
            getBrightnessConfig(R"'({ "brightness": 0.5 })'", &config));
  EXPECT_FLOAT_EQ(0.5, config.brightness);
}

TEST(BrightnessTraitTest, ParseBrightness_Two) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonParserRangeViolation,
            getBrightnessConfig(R"'({ "brightness": 2 })'", &config));
}

TEST(BrightnessTraitTest, ParseBrightness_Negative) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonParserRangeViolation,
            getBrightnessConfig(R"'({ "brightness": -0.5 })'", &config));
}

TEST(BrightnessTraitTest, ParseBrightness_GarbageIn) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedType,
            getBrightnessConfig(R"'({ "brightness": "foobar" })'", &config));
}

TEST(BrightnessTraitTest, ParseBrightness_EmptyInput) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusMissingRequiredKey,
            getBrightnessConfig(R"'({ })'", &config));
}

TEST(BrightnessTraitTest, ParseBrightness_Superposition) {
  Brightness_SetConfig config;
  ASSERT_EQ(kIotaStatusDuplicateKeyFound,
            getBrightnessConfig(R"'({ "brightness": 0.0, "brightness": 1.0 })'",
                                &config));
}
