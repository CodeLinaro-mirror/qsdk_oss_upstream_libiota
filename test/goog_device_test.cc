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

#include "iota/trait/gen/goog_device.h"

#include <memory>

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "iota/json_parser.h"
#include "test/buffer_util.h"
#include "test/command_util.h"
#include "test/string_util.h"

extern "C" {

// Declaration into the goog_device.c implementation.
IotaStatus GoogDevice_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogDevice_SetConfig_Params* obj);

}  // extern "C"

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

CustomDevicePtr MakeDevice(GoogDeviceTest* test_fixture, const char* name) {
  return CustomDevicePtr(GoogDevice_create(name, test_fixture));
}

class GoogDeviceTest : public ::testing::Test {
 public:
  void SetUp() override { device_trait_ = MakeDevice(this, "dev"); }

  void set_callback_should_fail(bool fail) { callback_should_fail_ = fail; }

  bool callback_should_fail() const { return callback_should_fail_; }

  GoogDevice* GetDeviceTrait() { return device_trait_.get(); }

  IotaTrait* GetTrait() {
    return reinterpret_cast<IotaTrait*>(GetDeviceTrait());
  }

  IotaStatus ParseParams(const char* json_str,
                         GoogDevice_SetConfig_Params* params) {
    IotaConstBuffer json_buf =
        iota_const_buffer((const uint8_t*)json_str, strlen(json_str));

    IotaJsonContext json_ctx;
    IotaStatus status = iota_tokenize_json(&json_ctx, &json_buf);

    if (!is_iota_status_success(status)) {
      return status;
    }

    int parent_token = 0;

    return GoogDevice_SetConfig_Params_jsmn_decode_(&json_ctx, parent_token,
                                                    params);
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
          "location" : "The Emerald City"})'";

  GoogDevice_SetConfig_Params params = {};
  ASSERT_EQ(kIotaStatusSuccess, ParseParams(device_input, &params));

  EXPECT_STREQ("The Emerald City", params.location);
  EXPECT_STREQ("fireball generator", params.name);
  EXPECT_STREQ("Generates giant fireballs on demand", params.description);
}

TEST_F(GoogDeviceTest, ParseDevice_EmptyInput) {
  GoogDevice_SetConfig_Params params = {};
  ASSERT_EQ(kIotaStatusMissingRequiredKey, ParseParams(R"'({})'", &params));
}

TEST_F(GoogDeviceTest, ParseDevice_MissingField) {
  const char device_input[] =
      R"'({"name" : "fireball generator", "location" : "The Emerald City"})'";

  GoogDevice_SetConfig_Params params = {};
  ASSERT_EQ(kIotaStatusMissingRequiredKey, ParseParams(device_input, &params));
}

TEST_F(GoogDeviceTest, ParseDevice_EmptyButValidValues) {
  const char device_input[] =
      R"'({"name" : "fireball generator",
          "description" : "",
          "location" : ""})'";

  GoogDevice_SetConfig_Params params = {};

  ASSERT_EQ(kIotaStatusSuccess, ParseParams(device_input, &params));

  EXPECT_STREQ("", params.location);
  EXPECT_STREQ("fireball generator", params.name);
  EXPECT_STREQ("", params.description);
}

TEST_F(GoogDeviceTest, ParseDevice_StringTooLong) {
  char device_input_format[] =
      R"'({"name" : "fireball generator", "location" : "", "description" : "%s"})'";

  std::string description(800, 'A');
  std::string input = StringPrintf(device_input_format, description.c_str());

  GoogDevice_SetConfig_Params params;
  ASSERT_EQ(kIotaStatusBufferTooSmall, ParseParams(input.c_str(), &params));
}

TEST_F(GoogDeviceTest, DispatchSuccess) {
  GoogDevice_set_callbacks(
      GetDeviceTrait(),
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
      GetDeviceTrait(),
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

  GoogDevice_State state{"foo", "bar", "baz"};
  GoogDevice_set_state(GetDeviceTrait(), &state);

  IotaJsonValue post_value = iota_json_object_callback(iota_trait_encode_state,
                                                       (const void*)GetTrait());
  TestBuffer post_result;
  EXPECT_TRUE(iota_json_encode_value(&post_value, &post_result.buf()));
  EXPECT_THAT(post_result.ToString(), ::testing::HasSubstr("foo"));
}

TEST_F(GoogDeviceTest, Device_PartialUpdate) {
  GoogDevice* device = GoogDevice_create("test_device", NULL);

  GoogDevice_State original_state =
      (GoogDevice_State){/* .name */ "name",
                         /* .location */ "location",
                         /* .description */ "description",
                         /* .serial_number */ "42",
                         /* .hardware_id */ "hardware_id",
                         /* .firmware_version */ "1234"};

  GoogDevice_set_state(device, &original_state);

  GoogDevice_State state;

  GoogDevice_get_state(device, &state);

  EXPECT_STREQ("name", state.name);
  EXPECT_STREQ("description", state.description);

  strcpy(state.name, "new name");
  strcpy(state.description, "new description");

  GoogDevice_set_state(device, &state);

  GoogDevice_get_state(device, &state);

  EXPECT_STREQ("new name", state.name);
  EXPECT_STREQ("new description", state.description);

  GoogDevice_destroy(device);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
