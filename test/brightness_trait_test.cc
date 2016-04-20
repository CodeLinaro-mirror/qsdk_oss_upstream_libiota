#include "iota/brightness_trait.h"
#include "iota/command.h"
#include "iota/const_buffer.h"

#include <string.h>

#include "gtest/gtest.h"

Brightness_SetConfig* getBrightnessConfig(const char* params) {
  IotaConstBuffer params_buf =
      iota_const_buffer((const uint8_t*)params, strlen(params));

  return (Brightness_SetConfig*)parse_parameters_buffer_(
      &params_buf, brightness_parse_parameters_using_tokens_);
}

TEST(BrightnessTraitTest, ParseBrightness_Zero) {
  Brightness_SetConfig* config =
      getBrightnessConfig(R"'({ "brightness": 0 })'");
  EXPECT_FLOAT_EQ(0, config->brightness);
}

TEST(BrightnessTraitTest, ParseBrightness_One) {
  Brightness_SetConfig* config =
      getBrightnessConfig(R"'({ "brightness": 1 })'");
  EXPECT_FLOAT_EQ(1, config->brightness);
}

TEST(BrightnessTraitTest, ParseBrightness_Half) {
  Brightness_SetConfig* config =
      getBrightnessConfig(R"'({ "brightness": 0.5 })'");
  EXPECT_FLOAT_EQ(0.5, config->brightness);
}

TEST(BrightnessTraitTest, ParseBrightness_Two) {
  Brightness_SetConfig* config =
      getBrightnessConfig(R"'({ "brightness": 2 })'");
  EXPECT_EQ(NULL, config);
}

TEST(BrightnessTraitTest, ParseBrightness_Negative) {
  Brightness_SetConfig* config =
      getBrightnessConfig(R"'({ "brightness": -0.5 })'");
  EXPECT_EQ(NULL, config);
}
