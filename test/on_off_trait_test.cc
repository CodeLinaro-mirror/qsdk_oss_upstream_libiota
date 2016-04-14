#include "iota/on_off_trait.h"

#include <string.h>

#include "gtest/gtest.h"

TEST(OnOffTraitTest, ParseState_ON) {
  const char* params = "{ \"state\": \"on\" }";
  OnOff_SetConfig* config =
      (OnOff_SetConfig*)onOff_parse_parameters(params, strlen(params));
  EXPECT_EQ(ON, config->state);
}

TEST(OnOffTraitTest, ParseState_OFF) {
  const char* params = "{ \"state\": \"off\" }";
  OnOff_SetConfig* config =
      (OnOff_SetConfig*)onOff_parse_parameters(params, strlen(params));
  EXPECT_EQ(OFF, config->state);
}

TEST(OnOffTraitTest, ParseState_Empty) {
  const char* params = "{  }";
  OnOff_SetConfig* config =
      (OnOff_SetConfig*)onOff_parse_parameters(params, strlen(params));
  EXPECT_EQ(INVALID, config->state);
}

TEST(OnOffTraitTest, ParseState_Garbage) {
  const char* params = "{ \"state\" : \"garbage\"  }";
  OnOff_SetConfig* config =
      (OnOff_SetConfig*)onOff_parse_parameters(params, strlen(params));
  EXPECT_EQ(INVALID, config->state);
}

TEST(OnOffTraitTest, ParseState_WrongType) {
  const char* params = "{ \"state\" : 1 }";
  OnOff_SetConfig* config =
      (OnOff_SetConfig*)onOff_parse_parameters(params, strlen(params));
  EXPECT_EQ(INVALID, config->state);
}
