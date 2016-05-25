// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "src/cloud/weave.h"
#include "src/cloud/weave_dispatch.h"
#include "src/trait/command_context.h"
#include "test/buffer_util.h"
#include "test/command_util.h"
#include "test/json_util.h"
#include "test/string_util.h"
#include "test/test_daemon.h"
#include "test/weave_util.h"

using ::testing::InSequence;
using ::testing::Return;
using ::testing::StartsWith;
using ::testing::_;

namespace iota {
namespace testing {
namespace {

std::string BuildCommandQueue(const std::string& id, const std::string& state) {
  return StringPrintf(R"'({
  "commands": [
    {
    "id": "%s",
    "deviceId": "TEST_DEVICE_ID",
    "component": "power_switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "%s"},
    "state": "queued",
    }
  ]})'", id.c_str(), state.c_str());
}

std::string BuildCommandUrl(const std::string& id) {
  return StringPrintf("https://www.googleapis.com/weave/v1/commands/%s",
                      id.c_str());
}

IotaTraitCommandContext ParseCommandContextOrDie(
    const IotaConstBuffer* command_json) {
  IotaTraitCommandContext command_context = {};
  IotaStatus parse_status =
      iota_trait_command_context_parse_json(&command_context, command_json);
  assert(iota_status_is_success(parse_status));
  return command_context;
}

TEST(WeaveCommandTest, CommandQueueDispatch) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse non_empty_command_queue(kDefaultCommandQueue);

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&non_empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  TestHttpcJsonResponse patch_result("");

  std::string expected = CompactJson(R"'({
      "id" : "TEST_DEVICE_IDfe6b7b41e-b228-ef70-3c45-51f560f62826",
      "state" : "done"
    })'");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, expected))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandQueueDispatchSkipErrors) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // A command queue where the first element is in an unexpected state.
  const char kErrorQueue[] = R"'({
    "commands": [
      {
      "kind": "weave#command",
      "id": "TEST_DEVICE_ID_error",
      "deviceId": "TEST_DEVICE_ID",
      "creatorEmail": "fakeItUntilYouMakeIt",
      "component": "power_switch",
      "name": "onOff.setConfig",
      "parameters": {
        "state": "on"
      },
      "state": "error",
      "creationTimeMs": "1461703157481",
      "expirationTimeMs": "1461703457481",
      "expirationTimeoutMs": "300000"
      },
      {
      "kind": "weave#command",
      "id": "TEST_DEVICE_ID_pending",
      "deviceId": "TEST_DEVICE_ID",
      "creatorEmail": "fakeItUntilYouMakeIt",
      "component": "power_switch",
      "name": "onOff.setConfig",
      "parameters": {
        "state": "on"
      },
      "state": "inProgress",
      "creationTimeMs": "1461703157481",
      "expirationTimeMs": "1461703457481",
      "expirationTimeoutMs": "300000"
      },
      {
      "kind": "weave#command",
      "id": "TEST_DEVICE_ID_good",
      "deviceId": "TEST_DEVICE_ID",
      "creatorEmail": "fakeItUntilYouMakeIt",
      "component": "power_switch",
      "name": "onOff.setConfig",
      "parameters": {
        "state": "on"
      },
      "state": "queued",
      "creationTimeMs": "1461703157481",
      "expirationTimeMs": "1461703457481",
      "expirationTimeoutMs": "300000"
      }
    ]})'";

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse error_queue(kErrorQueue);
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&error_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  TestHttpcJsonResponse patch_result("");

  std::string expected = CompactJson(R"'({
      "id" : "TEST_DEVICE_ID_good",
      "state" : "done"
    })'");

  const char kGoodCommandUrl[] =
      "https://www.googleapis.com/weave/v1/commands/TEST_DEVICE_ID_good";
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kGoodCommandUrl, expected))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandQueueDispatchFailure) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse non_empty_command_queue(kDefaultCommandQueue);

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&non_empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  TestHttpcJsonResponse patch_result("");

  std::string expected = CompactJson(R"'({
      "id" : "TEST_DEVICE_IDfe6b7b41e-b228-ef70-3c45-51f560f62826",
      "state" : "aborted",
      "error": {"code": "unknown"}
    })'");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, expected))
      .WillOnce(Return(&patch_result));

  EXPECT_CALL(daemon.on_off_handler(), SetConfig(_, _, _, _))
      .WillOnce(Return(kIotaTraitCallbackStatusFailure));

  daemon.RunUntilInactive();
}

// Verifies that commands continue to execute in the face of state errors.
TEST(WeaveCommandTest, CommandQueueDispatchWithPersistentStateFailures) {
  TestDaemon daemon;
  // TODO(mcolagrosso): Update (or add new) test to get commands via GCM.
  // This test depends on the device fetching the command queue.
  daemon.FakeDisableGcm();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // Consistently fail the state update requests.
  TestHttpcFatalResponse fatal_error;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(_, kDefaultDeviceStateUrl, _))
      .WillRepeatedly(Return(&fatal_error));

  for (int i = 0; i < 3; ++i) {
    std::string id = StringPrintf("command%02d", i);

    // Set up the command queue to return an on/off command.
    TestHttpcJsonResponse command_queue(
        BuildCommandQueue(id, (i % 2 == 1 ? "on" : "off")));
    EXPECT_CALL(daemon.httpc(),
                GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
        .WillOnce(Return(&command_queue))
        .RetiresOnSaturation();

    // Verify that the i-th command is completed.
    std::string expected = CompactJson(StringPrintf(R"'({
      "id" : "%s",
      "state" : "done"
    })'", id.c_str()));
    TestHttpcJsonResponse patch_result("");
    EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                            BuildCommandUrl(id), expected))
        .WillOnce(Return(&patch_result))
        .RetiresOnSaturation();

    // Poll and execute the current commands.
    daemon.RunUntilInactive();
    // Advance by the polling interval to ensure the next interval queries the
    // queue.
    daemon.time().AdvanceTime(14);
  }
  // The test passes if the expectations are met.
}

TEST(WeaveCommandTest, DispatchPresent) {
  TestDaemon daemon;

  TestBuffer command_json(R"'({
    "component": "power_switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "on"},
    "id": "McOven",
    "state": "queued"
    })'");
  IotaTraitCommandContext command_context =
      ParseCommandContextOrDie(&command_json.const_buf());

  IotaWeaveCommand command_result;
  iota_weave_command_init(&command_result);

  EXPECT_EQ(
      kIotaStatusSuccess,
      iota_weave_dispatch(daemon.device(), &command_context, &command_result));
  EXPECT_EQ(kIotaStatusSuccess, command_result.status);
}

TEST(WeaveCommandTest, DispatchNoHandler) {
  TestDaemon daemon;
  daemon.ClearOnOffCallbacks();

  TestBuffer command_json(R"'({
    "component": "power_switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "on"},
    "id": "McOven",
    "state": "queued"
    })'");
  IotaTraitCommandContext command_context =
      ParseCommandContextOrDie(&command_json.const_buf());

  IotaWeaveCommand command_result;
  iota_weave_command_init(&command_result);

  EXPECT_EQ(
      kIotaStatusTraitNoHandlerForCommand,
      iota_weave_dispatch(daemon.device(), &command_context, &command_result));
  EXPECT_EQ(kIotaStatusTraitNoHandlerForCommand, command_result.status);
}

TEST(WeaveCommandTest, DispatchInvalidParameters) {
  TestDaemon daemon;
  TestBuffer command_json(R"'({
    "component": "power_switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "helicopter"},
    "id": "McOven",
    "state": "queued"
    })'");
  IotaTraitCommandContext command_context =
      ParseCommandContextOrDie(&command_json.const_buf());

  IotaWeaveCommand command_result;
  iota_weave_command_init(&command_result);

  EXPECT_EQ(
      kIotaStatusJsonUnexpectedValue,
      iota_weave_dispatch(daemon.device(), &command_context, &command_result));
  EXPECT_EQ(kIotaStatusJsonUnexpectedValue, command_result.status);
}

TEST(WeaveCommandTest, DispatchComponentNotPresent) {
  TestDaemon daemon;

  TestBuffer command_json(R"'({
    "component": "not_a_present_component",
    "name": "trait.name",
    "parameters": {"state": "on"},
    "id": "McOven",
    "state": "queued"
    })'");
  IotaTraitCommandContext command_context =
      ParseCommandContextOrDie(&command_json.const_buf());

  IotaWeaveCommand command_result;
  iota_weave_command_init(&command_result);

  EXPECT_EQ(
      kIotaStatusCommandComponentNotFound,
      iota_weave_dispatch(daemon.device(), &command_context, &command_result));
  EXPECT_EQ(kIotaStatusCommandComponentNotFound, command_result.status);
}

TEST(WeaveTest, DispatchCommandNameMissing) {
  TestBuffer command_json(R"'({
    "component": "power_switch",
    "parameters": {"state": "on"},
    "id": "McOven"
    })'");

  IotaTraitCommandContext command_context = {};

  EXPECT_NE(kIotaStatusSuccess,
            iota_trait_command_context_parse_json(&command_context,
                                                  &command_json.const_buf()));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
