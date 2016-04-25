#include "iota/command.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/trait/command_context.h"
#include "iota/trait/onoff.h"
#include "src/trait/command_context.h"

#include <string.h>

#include "gtest/gtest.h"

IotaStatus get_on_off_config(const char* params, OnOff_SetConfig* config) {
  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)params, strlen(params));

  IotaJsonContext cmd_ctx;

  IotaStatus status = iota_tokenize_json(&cmd_ctx, &json_buf);

  if (!iota_status_is_success(status)) {
    return status;
  }

  IotaField config_params_table[] = {
      iota_field_enum(kOnOffTraitConfigState, &config->state,
                      kIotaFieldRequired, kOnOffStateTable,
                      kOnOffStateTableSize),
  };

  const size_t config_table_size =
      sizeof(config_params_table) / sizeof(IotaField);

  return iota_scan_json(&cmd_ctx, config_params_table, config_table_size, 0);
}

TEST(OnOffTraitTest, ParseState_ON) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_on_off_config(R"'({ "state": "on" })'", &config));
  EXPECT_EQ(ON_OFF_STATE_ON, config.state);
}

TEST(OnOffTraitTest, ParseState_OFF) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusSuccess,
            get_on_off_config(R"'({ "state": "off" })'", &config));
  EXPECT_EQ(ON_OFF_STATE_OFF, config.state);
}

TEST(OnOffTraitTest, ParseState_Empty) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusMissingRequiredKey,
            get_on_off_config(R"'({ })'", &config));
}

TEST(OnOffTraitTest, ParseState_Garbage) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedValue,
            get_on_off_config(R"'({ "state": "foobar" })'", &config));
}

TEST(OnOffTraitTest, ParseState_WrongType) {
  OnOff_SetConfig config;
  ASSERT_EQ(kIotaStatusJsonUnexpectedType,
            get_on_off_config(R"'({ "state": 1 })'", &config));
}
