#include "iota/command.h"
#include "iota/const_buffer.h"
#include "iota/on_off_trait.h"
#include "iota/status.h"

#include <string.h>

#include "gtest/gtest.h"

IotaStatus getOnOffConfig(const char* params, OnOff_SetConfig* config) {
  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)params, strlen(params));

  CommandContext_ cmd_ctx = {.json = &json_buf};
  iota_tokenize_json(&cmd_ctx);

  IotaField config_params_table[] = {
      iota_create_enum_field("state", &config->state, true, kOnOffStateTable,
                             kOnOffStateTableSize),
  };

  const size_t config_table_size =
      sizeof(config_params_table) / sizeof(IotaField);

  return iota_scan_json(&cmd_ctx, config_params_table, config_table_size, 0);
}

TEST(OnOffTraitTest, ParseState_ON) {
  OnOff_SetConfig config;
  getOnOffConfig(R"'({ "state": "on" })'", &config);
  EXPECT_EQ(ON_OFF_STATE_ON, config.state);
}

TEST(OnOffTraitTest, ParseState_OFF) {
  OnOff_SetConfig config;
  getOnOffConfig(R"'({ "state": "off" })'", &config);
  EXPECT_EQ(ON_OFF_STATE_OFF, config.state);
}

TEST(OnOffTraitTest, ParseState_Empty) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusMissingRequiredKey, getOnOffConfig(R"'({ })'", &config));
}

TEST(OnOffTraitTest, ParseState_Garbage) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedValue,
            getOnOffConfig(R"'({ "state": "foobar" })'", &config));
}

TEST(OnOffTraitTest, ParseState_WrongType) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedType,
            getOnOffConfig(R"'({ "state": 1 })'", &config));
}
