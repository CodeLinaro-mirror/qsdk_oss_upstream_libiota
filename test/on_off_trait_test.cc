#include "iota/command.h"
#include "iota/on_off_trait.h"

#include <string.h>

#include "gtest/gtest.h"

OnOff_SetConfig* getOnOffConfig(const char* params) {
  IotaConstBuffer params_buf =
      iota_const_buffer((const uint8_t*)params, strlen(params));

  return (OnOff_SetConfig*)parse_parameters_buffer_(
      &params_buf, onOff_parse_parameters_using_tokens_);
}

TEST(OnOffTraitTest, ParseState_ON) {
  OnOff_SetConfig* config = getOnOffConfig(R"'({ "state": "on" })'");
  EXPECT_EQ(ON, config->state);
}

TEST(OnOffTraitTest, ParseState_OFF) {
  OnOff_SetConfig* config = getOnOffConfig(R"'({ "state": "off" })'");
  EXPECT_EQ(OFF, config->state);
}

TEST(OnOffTraitTest, ParseState_Empty) {
  OnOff_SetConfig* config = getOnOffConfig(R"'({ })'");
  EXPECT_EQ(NULL, config);
}

TEST(OnOffTraitTest, ParseState_Garbage) {
  OnOff_SetConfig* config = getOnOffConfig(R"'({ "state" : "garbage" })'");
  EXPECT_EQ(NULL, config);
}

TEST(OnOffTraitTest, ParseState_WrongType) {
  OnOff_SetConfig* config = getOnOffConfig(R"'({ "state" : 1 })'");
  EXPECT_EQ(NULL, config);
}
