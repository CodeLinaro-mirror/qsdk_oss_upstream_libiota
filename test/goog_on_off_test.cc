// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/gen/goog_on_off.h"

#include <memory>

#include "iota/json_parser.h"
#include "iota/trait/trait.h"
#include "src/trait/command_context.h"

#include "gtest/gtest.h"

extern "C" {

// Declaration into the goog_on_off.c implementation.
IotaStatus GoogOnOff_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogOnOff_SetConfig_Params* obj);

}  // extern "C"

struct GoogOnOffDeleter {
  void operator()(GoogOnOff* trait) { GoogOnOff_destroy(trait); }
};

using CustomOnOffPtr = std::unique_ptr<GoogOnOff, GoogOnOffDeleter>;

CustomOnOffPtr MakeOnOff(const std::string& name) {
  return CustomOnOffPtr(GoogOnOff_create(name.c_str(), nullptr));
}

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

  return GoogOnOff_SetConfig_Params_jsmn_decode_(&json_ctx, parent_token,
                                                 params);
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

extern "C" {

static int test_switch_state;

static IotaStatus set_config_handler(GoogOnOff* on_off_trait,
                                     GoogOnOff_SetConfig_Params* params,
                                     GoogOnOff_SetConfig_Results* result,
                                     GoogOnOff_Errors* error,
                                     void* user_data) {
  test_switch_state = params->state;
  return kIotaStatusSuccess;
}

}  // extern "C"

IotaStatus dispatch_on_off_config(const char* json_str, IotaBuffer* result) {
  test_switch_state = -1;
  CustomOnOffPtr unique_on_off_trait = MakeOnOff("switch");
  GoogOnOff* on_off_trait = unique_on_off_trait.get();
  GoogOnOff_set_callbacks(
      on_off_trait, (GoogOnOff_Handlers){.set_config = set_config_handler});

  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)json_str, strlen(json_str));

  const char command_name[] = "onOff.setConfig";

  struct IotaTraitCommandContext_ command_context;
  IotaStatus status =
      iota_tokenize_json((IotaJsonContext*)&command_context, &json_buf);

  if (!iota_status_is_success(status)) {
    return status;
  }

  // Set the command_name and parameter_index which would normally be
  // pulled from the input.
  command_context.parameter_index = 0;
  iota_const_buffer_init(&(command_context.command_name),
                         (const uint8_t*)command_name, strlen(command_name));

  IotaStatus dispatch_status = iota_trait_dispatch_command(
      (IotaTrait*)on_off_trait, &command_context, result);

  return dispatch_status;
}

TEST(GoogOnOffTest, Dispatch_On) {
  const char json_str[] = R"'({ "state": "on" })'";
  uint8_t bytes[64];
  IotaBuffer result = iota_buffer(bytes, 0, sizeof(bytes));

  dispatch_on_off_config(json_str, &result);

  EXPECT_EQ(GoogOnOff_ON_OFF_STATE_ON, test_switch_state);
}

TEST(GoogOnOffTest, Dispatch_Off) {
  const char json_str[] = R"'({ "state": "off" })'";
  uint8_t bytes[64];
  IotaBuffer result = iota_buffer(bytes, 0, sizeof(bytes));

  dispatch_on_off_config(json_str, &result);

  EXPECT_EQ(GoogOnOff_ON_OFF_STATE_OFF, test_switch_state);
}

TEST(GoogOnOffTest, SetStateVersion) {
  CustomOnOffPtr on_off = MakeOnOff("switch");

  IotaTrait* trait = reinterpret_cast<IotaTrait*>(on_off.get());
  IotaStateVersion version = iota_trait_get_state_version(trait);

  GoogOnOff_set_state(on_off.get(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_OFF});

  // Verify the version changes with the state change.
  EXPECT_NE(version, iota_trait_get_state_version(trait));
}
