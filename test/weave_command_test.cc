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

class FakeCommand {
 public:
  FakeCommand(std::string id,
              std::string on_off_state,
              std::string command_state)
      : id_(std::move(id)),
        on_off_state_(std::move(on_off_state)),
        command_state_(std::move(command_state)) {}

  FakeCommand(std::string id, std::string onOffState)
      : FakeCommand(std::move(id), std::move(onOffState), "queued") {}

  FakeCommand(std::string id) : FakeCommand(std::move(id), "on") {}

  std::string ToString() const {
    static const char fmt[] = R"'({
      "id": "%s",
      "deviceId": "TEST_DEVICE_ID",
      "component": "powerSwitch",
      "name": "onOff.setConfig",
      "parameters": {"state": "%s"},
      "state": "%s",
      })'";
    return StringPrintf(fmt, id_.c_str(), on_off_state_.c_str(),
                        command_state_.c_str());
  }

 private:
  std::string id_;
  std::string on_off_state_;
  std::string command_state_;
};

std::string BuildMultiCommandQueue(std::vector<FakeCommand> commands) {
  if (commands.empty()) {
    return "{}";
  }

  std::string cmdq = R"'({"commands": [)'";

  for (size_t i = 0; i < commands.size(); ++i) {
    if (i > 0) {
      cmdq.append(", ");
    }
    cmdq.append(commands[i].ToString());
  }
  cmdq.append("]}");
  return cmdq;
}

// TODO(jmccullough): Refactor into common FakeCommand interface.
std::string BuildCommandQueue(const std::string& id, const std::string& state) {
  return BuildMultiCommandQueue({{id, state}});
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
      "component": "powerSwitch",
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
      "component": "powerSwitch",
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
      "component": "powerSwitch",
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

TEST(WeaveCommandTest, CommandQueueDispatchSingleExecution) {
  // Verifies the command queue blocks for the first command to complete its
  // state update before processing the next one.
  TestDaemon daemon;
  // Force polling.
  daemon.FakeGcmDisable();
  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  const std::string kFirstId = "a";
  const std::string kSecondId = "b";

  TestHttpcJsonResponse multi_cmdq(
      BuildMultiCommandQueue({FakeCommand(kFirstId), FakeCommand(kSecondId)}));

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&multi_cmdq))
      .RetiresOnSaturation();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  TestHttpcJsonResponse first_patch_result("");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, BuildCommandUrl(kFirstId), _))
      .WillOnce(Return(&first_patch_result));

  // Pause the patch result to verify that we do not re-query the command queue
  // or update the second.
  first_patch_result.Pause();
  daemon.RunUntilInactive();

  // Pause verified
  first_patch_result.Resume();

  // Set up the remainder of the command queue processing.
  // The remainder of the command queue.
  TestHttpcJsonResponse remaining_cmdq(
      BuildMultiCommandQueue({FakeCommand(kSecondId)}));
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&remaining_cmdq))
      .RetiresOnSaturation();

  TestHttpcJsonResponse second_patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, BuildCommandUrl(kSecondId), _))
      .WillOnce(Return(&second_patch_result))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
}

// Verifies that commands continue to execute in the face of state errors.
TEST(WeaveCommandTest, CommandQueueDispatchWithPersistentStateFailures) {
  TestDaemon daemon;
  // TODO(mcolagrosso): Update (or add new) test to get commands via GCM.
  // This test depends on the device fetching the command queue.
  daemon.FakeGcmDisable();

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
    "component": "powerSwitch",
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
    "component": "powerSwitch",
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
    "component": "powerSwitch",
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
    "component": "powerSwitch",
    "parameters": {"state": "on"},
    "id": "McOven"
    })'");

  IotaTraitCommandContext command_context = {};

  EXPECT_NE(kIotaStatusSuccess,
            iota_trait_command_context_parse_json(&command_context,
                                                  &command_json.const_buf()));
}

TEST(WeaveCommandTest, CommandQueueDispatchDuplicateCommand) {
  TestDaemon daemon;
  // This test uses polling to deliver the same command twice.
  daemon.FakeGcmDisable();

  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  std::string id = "THE_ONE_COMMAND_ID";

  TestHttpcJsonResponse command_queue(BuildCommandQueue(id, "on"));
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&command_queue));

  std::string expected = CompactJson(R"'({
      "id" : "THE_ONE_COMMAND_ID",
      "state" : "done"
    })'");

  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, BuildCommandUrl(id), expected))
      .WillOnce(Return(&patch_result));

  // The device polls the queue, dispatches the command, and patches the command
  // status.
  daemon.RunUntilInactive();

  daemon.time().AdvanceTime(14);

  // Polling this time returns the same command queue with the same command in
  // it.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&command_queue));

  // The device polls the queue again, but doesn't dispatch the duplicate
  // command.
  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandQueueDispatchDuplicateCommandsFromGcm) {
  TestDaemon daemon;
  TestBuffer command0_json(FakeCommand("command0").ToString());
  TestBuffer command1_json(FakeCommand("command1").ToString());

  EXPECT_EQ(kIotaStatusSuccess,
            iota_weave_cloud_dispatch_from_gcm(daemon.cloud(),
                                               &command0_json.const_buf()));
  EXPECT_EQ(kIotaStatusSuccess,
            iota_weave_cloud_dispatch_from_gcm(daemon.cloud(),
                                               &command1_json.const_buf()));

  EXPECT_EQ(kIotaStatusWeaveLocalCommandQueueCommandExists,
            iota_weave_cloud_dispatch_from_gcm(daemon.cloud(),
                                               &command0_json.const_buf()));

  // Fill up the local command queue's dispatched set.
  for (size_t i = 2; i < IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT; ++i) {
    TestBuffer next_command_json(
        FakeCommand(StringPrintf("command%02d", (int)i)).ToString());
    EXPECT_EQ(kIotaStatusSuccess,
              iota_weave_cloud_dispatch_from_gcm(
                  daemon.cloud(), &next_command_json.const_buf()));
  }

  // One too many.
  TestBuffer command10_json(FakeCommand("command20sadfdsafdsa").ToString());
  EXPECT_EQ(kIotaStatusWeaveLocalCommandQueueFull,
            iota_weave_cloud_dispatch_from_gcm(daemon.cloud(),
                                               &command10_json.const_buf()));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
