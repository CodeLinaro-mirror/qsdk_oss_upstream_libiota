/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "iota/schema/traits/goog_device.h"

#include <memory>

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "iota/json_parser.h"
#include "test/buffer_util.h"
#include "test/command_util.h"
#include "test/string_util.h"

namespace iota {
namespace testing {
namespace {

static constexpr char kDeviceCommand[] = R"'({
    "kind": "weave#command",
    "id": "an_id",
    "deviceId": "TEST_DEVICE_ID",
    "creatorEmail": "fakeItUntilYouMakeIt",
    "component": "dev",
    "name": "device.setConfig",
    "parameters": {
      "name": "bob",
      "location": "ether",
      "description": "owl"
    },
    "state": "queued",
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "expirationTimeoutMs": "300000"
  })'";

struct GoogDeviceDeleter {
  void operator()(GoogDevice* trait) { GoogDevice_destroy(trait); }
};

using CustomDevicePtr = std::unique_ptr<GoogDevice, GoogDeviceDeleter>;

class GoogDeviceTest;

CustomDevicePtr MakeDevice(const char* name) {
  return CustomDevicePtr(GoogDevice_create(name));
}

class GoogDeviceTest : public ::testing::Test {
 public:
  void SetUp() override { device_trait_ = MakeDevice("dev"); }

  void set_callback_should_fail(bool fail) { callback_should_fail_ = fail; }

  bool callback_should_fail() const { return callback_should_fail_; }

  GoogDevice* GetDeviceTrait() { return device_trait_.get(); }

  IotaTrait* GetTrait() {
    return reinterpret_cast<IotaTrait*>(GetDeviceTrait());
  }

  IotaStatus ParseState(const char* json_str, GoogDevice_State* state) {
    IotaConstBuffer json_buf =
        iota_const_buffer((const uint8_t*)json_str, strlen(json_str));

    return GoogDevice_State_update_from_json(state, &json_buf);
  }

 private:
  CustomDevicePtr device_trait_;
  bool callback_should_fail_ = false;
};

static IotaTraitCallbackStatus set_config_handler(
    GoogDevice* device_trait,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* error,
    void* user_data) {
  GoogDeviceTest* test_fixture = (GoogDeviceTest*)user_data;

  if (test_fixture->callback_should_fail()) {
    *error = GoogDevice_ERROR_UNKNOWN;
    return kIotaTraitCallbackStatusFailure;
  }
  return kIotaTraitCallbackStatusSuccess;
}

TEST_F(GoogDeviceTest, ParseDevice_ValidInput) {
  const char device_input[] =
      R"'({"name" : "fireball generator",
          "description" : "Generates giant fireballs on demand",
          "location" : "The Emerald City",
          "hardwareId": "seven of nine",
          "serialNumber": "cheerios",
          "firmwareVersion": "yes"
         })'";

  GoogDevice_State state = {};
  ASSERT_EQ(kIotaStatusSuccess, ParseState(device_input, &state));

  EXPECT_STREQ("The Emerald City", IOTA_MAP_GET(&state, location));
  EXPECT_STREQ("fireball generator", IOTA_MAP_GET(&state, name));
  EXPECT_STREQ("Generates giant fireballs on demand",
               IOTA_MAP_GET(&state, description));
}

TEST_F(GoogDeviceTest, ParseDevice_EmptyInput) {
  GoogDevice_State state = {};
  ASSERT_EQ(kIotaStatusMissingRequiredKey, ParseState(R"'({})'", &state));
}

TEST_F(GoogDeviceTest, ParseDevice_MissingField) {
  const char device_input[] =
      R"'({"name" : "fireball generator", "location" : "The Emerald City"})'";

  GoogDevice_State state = {};
  ASSERT_EQ(kIotaStatusMissingRequiredKey, ParseState(device_input, &state));
}

TEST_F(GoogDeviceTest, ParseDevice_EmptyButValidValues) {
  const char device_input[] =
      R"'({"name" : "fireball generator",
          "description" : "",
          "location" : "",
          "hardwareId": "",
          "serialNumber": "",
          "firmwareVersion": ""})'";

  GoogDevice_State state = {};

  ASSERT_EQ(kIotaStatusSuccess, ParseState(device_input, &state));

  EXPECT_STREQ("fireball generator", IOTA_MAP_GET(&state, name));
  EXPECT_STREQ("", IOTA_MAP_GET(&state, location));
  EXPECT_STREQ("", IOTA_MAP_GET(&state, description));
  EXPECT_STREQ("", IOTA_MAP_GET(&state, hardware_id));
  EXPECT_STREQ("", IOTA_MAP_GET(&state, serial_number));
  EXPECT_STREQ("", IOTA_MAP_GET(&state, firmware_version));
}

TEST_F(GoogDeviceTest, ParseDevice_StringTooLong) {
  char device_input_format[] =
      R"'({"name" : "fireball generator", "location" : "", "description" : "%s"})'";

  std::string description(800, 'A');
  std::string input = StringPrintf(device_input_format, description.c_str());

  GoogDevice_State state;
  ASSERT_EQ(kIotaStatusBufferTooSmall, ParseState(input.c_str(), &state));
}

TEST_F(GoogDeviceTest, DispatchSuccess) {
  GoogDevice_set_callbacks(
      GetDeviceTrait(), this,
      (GoogDevice_Handlers){.set_config = set_config_handler});

  TestBuffer command(kDeviceCommand);
  IotaTraitCommandContext context =
      ParseCommandContextOrDie(&command.const_buf());

  TestBuffer result;
  EXPECT_EQ(kIotaStatusSuccess,
            GoogDevice_dispatch(GetDeviceTrait(), &context, &result.buf()));
}

TEST_F(GoogDeviceTest, DispatchFailure) {
  GoogDevice_set_callbacks(
      GetDeviceTrait(), this,
      (GoogDevice_Handlers){.set_config = set_config_handler});
  set_callback_should_fail(true);

  TestBuffer command(kDeviceCommand);
  IotaTraitCommandContext context =
      ParseCommandContextOrDie(&command.const_buf());

  TestBuffer result;
  EXPECT_EQ(kIotaStatusTraitCallbackFailure,
            GoogDevice_dispatch(GetDeviceTrait(), &context, &result.buf()));
}

TEST_F(GoogDeviceTest, StateEncoding) {
  IotaJsonValue pre_value = iota_json_object_callback(iota_trait_encode_state,
                                                      (const void*)GetTrait());
  TestBuffer pre_result;
  EXPECT_TRUE(iota_json_encode_value(&pre_value, &pre_result.buf()));
  EXPECT_THAT(pre_result.ToString(),
              ::testing::Not(::testing::HasSubstr("foo")));

  IOTA_MAP_SET(GoogDevice_get_state(GetDeviceTrait()), name, "foo");

  IotaJsonValue post_value = iota_json_object_callback(iota_trait_encode_state,
                                                       (const void*)GetTrait());
  TestBuffer post_result;
  EXPECT_TRUE(iota_json_encode_value(&post_value, &post_result.buf()));
  EXPECT_THAT(post_result.ToString(), ::testing::HasSubstr("foo"));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
