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

#include <string>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "src/cloud/weave.h"
#include "src/cloud/weave_dispatch.h"
#include "src/cloud/weave_state_machine.h"
#include "src/schema/command_context.h"
#include "test/buffer_util.h"
#include "test/command_util.h"
#include "test/gcm_util.h"
#include "test/json_util.h"
#include "test/string_util.h"
#include "test/test_command.h"
#include "test/test_daemon.h"
#include "test/test_trait.h"
#include "test/weave_util.h"

using ::testing::DoAll;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::StartsWith;
using ::testing::WithArgs;
using ::testing::_;

namespace iota {
namespace testing {
namespace {

static constexpr char kError[] = "ERROR";
static constexpr char kQueued[] = "QUEUED";

TEST(WeaveCommandTest, CommandQueueDispatch) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse non_empty_command_queue(kDefaultCommandQueue);

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&non_empty_command_queue));

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestHttpcJsonResponse patch_result("");

  std::string expected = CompactJson(R"'({
      "id" : "fe6b7b41e-b228-ef70-3c45-51f560f62826",
      "state" : "done"
    })'");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, expected))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandQueueDispatchAbortErrors) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();
  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // A command queue where the first element is in an unexpected state.
  TestHttpcJsonResponse error_queue(
      TestCommandQueue(
          {TestCommand::BuildOnOff("TEST_DEVICE_ID_error", "on", kError),
           TestCommand::BuildOnOff("TEST_DEVICE_ID_good", "on", kQueued)})
          .ToString());
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&error_queue));

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestHttpcJsonResponse patch_result("");

  std::string good_expected = CompactJson(R"'({
      "id" : "TEST_DEVICE_ID_good",
      "state" : "done"
    })'");

  const char kGoodCommandUrl[] = IOTA_WEAVE_URL "/commands/TEST_DEVICE_ID_good";
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kGoodCommandUrl, good_expected))
      .WillOnce(Return(&patch_result));

  std::string error_expected = CompactJson(R"'({
      "id" : "TEST_DEVICE_ID_error",
      "state" : "aborted"
    })'");
  const char kErrorCommandUrl[] =
      IOTA_WEAVE_URL "/commands/TEST_DEVICE_ID_error";
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          kErrorCommandUrl, error_expected))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandQueueDispatchFailure) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse non_empty_command_queue(kDefaultCommandQueue);

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&non_empty_command_queue));

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestHttpcJsonResponse patch_result("");

  std::string expected = CompactJson(R"'({
      "id" : "fe6b7b41e-b228-ef70-3c45-51f560f62826",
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

  TestCommand first_command = TestCommand::BuildOnOff("a");
  TestCommand second_command = TestCommand::BuildOnOff("b");

  TestHttpcJsonResponse multi_cmdq(
      TestCommandQueue({first_command, second_command}).ToString());

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&multi_cmdq))
      .RetiresOnSaturation();

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestHttpcJsonResponse first_patch_result("");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, first_command.GetUrl(), _))
      .WillOnce(Return(&first_patch_result));

  // Pause the patch result to verify that we do not re-query the command queue
  // or update the second.
  first_patch_result.Pause();
  daemon.RunUntilInactive();

  // Pause verified
  first_patch_result.Resume();

  TestHttpcJsonResponse second_patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, second_command.GetUrl(), _))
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

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  // Consistently fail the state update requests.
  TestHttpcFatalResponse fatal_error;
  EXPECT_CALL(daemon.httpc(), GetResponse(_, kDefaultDeviceStateUrl, _))
      .WillRepeatedly(Return(&fatal_error));

  for (int i = 0; i < 3; ++i) {
    std::string id = StringPrintf("command%02d", i);
    TestCommand cmd = TestCommand::BuildOnOff(id, (i % 2 == 1 ? "on" : "off"));

    // Set up the command queue to return an on/off command.
    TestHttpcJsonResponse command_queue(TestCommandQueue({cmd}).ToString());
    EXPECT_CALL(
        daemon.httpc(),
        GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
        .WillOnce(Return(&command_queue))
        .RetiresOnSaturation();

    // Verify that the i-th command is completed.
    std::string expected = CompactJson(StringPrintf(R"'({
      "id" : "%s",
      "state" : "done"
    })'", id.c_str()));
    TestHttpcJsonResponse patch_result("");
    EXPECT_CALL(daemon.httpc(),
                GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), expected))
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
    "name": "commands/McOven",
    "deviceName": "devices/TEST_DEVICE_ID",
    "commandName": "powerSwitch/onOff.setConfig",
    "parameters": {"state": "on"},
    "state": "QUEUED"
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "lastUpdateTimeMs": "1461703157481"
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
    "name": "commands/McOven",
    "deviceName": "devices/TEST_DEVICE_ID",
    "commandName": "powerSwitch/onOff.setConfig",
    "parameters": {"state": "on"},
    "state": "QUEUED"
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "lastUpdateTimeMs": "1461703157481"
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
    "name": "commands/McOven",
    "deviceName": "devices/TEST_DEVICE_ID",
    "commandName": "powerSwitch/onOff.setConfig",
    "parameters": {"state": "helicopter"},
    "state": "QUEUED"
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "lastUpdateTimeMs": "1461703157481"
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
    "name": "commands/McOven",
    "deviceName": "devices/TEST_DEVICE_ID",
    "commandName": "not_a_present_component/onOff.setConfig",
    "parameters": {"state": "helicopter"},
    "state": "QUEUED"
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "lastUpdateTimeMs": "1461703157481"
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

TEST(WeaveCommandTest, DispatchCommandNameMissing) {
  TestBuffer command_json(R"'({
    "name": "commands/McOven",
    "deviceName": "devices/TEST_DEVICE_ID",
    "commandName": "not_a_present_component",
    "parameters": {"state": "on"},
    "state": "QUEUED"
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "lastUpdateTimeMs": "1461703157481"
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

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestCommand cmd = TestCommand::BuildOnOff("THE_ONE_COMMAND_ID");

  TestHttpcJsonResponse command_queue(TestCommandQueue({cmd}).ToString());
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&command_queue));

  std::string expected = CompactJson(R"'({
      "id" : "THE_ONE_COMMAND_ID",
      "state" : "done"
    })'");

  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), expected))
      .WillOnce(Return(&patch_result));

  // The device polls the queue, dispatches the command, and patches the command
  // status.
  daemon.RunUntilInactive();

  daemon.time().AdvanceTime(14);

  // Polling this time returns the same command queue with the same command in
  // it.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&command_queue));

  // The device polls the queue again, but doesn't dispatch the duplicate
  // command.
  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandQueueDispatchDuplicateCommandsFromGcm) {
  TestDaemon daemon;
  TestBuffer command0_json(TestCommand::BuildOnOff("command0").ToString());
  TestBuffer command1_json(TestCommand::BuildOnOff("command1").ToString());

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
        TestCommand::BuildOnOff(StringPrintf("command%02d", (int)i))
            .ToString());
    EXPECT_EQ(kIotaStatusSuccess,
              iota_weave_cloud_dispatch_from_gcm(
                  daemon.cloud(), &next_command_json.const_buf()));
  }

  // One too many.
  TestBuffer command10_json(
      TestCommand::BuildOnOff("command20sadfdsafdsa").ToString());
  EXPECT_EQ(kIotaStatusWeaveLocalCommandQueueFull,
            iota_weave_cloud_dispatch_from_gcm(daemon.cloud(),
                                               &command10_json.const_buf()));
}

TEST(WeaveCommandTest, TestCommandQueueCompletion) {
  TestCommandQueue cmdq({TestCommand::BuildOnOff("one")});

  EXPECT_NE("{}", cmdq.ToString());

  cmdq.SetStateForName("commands/one", "DONE");

  EXPECT_EQ("{}", cmdq.ToString());
}

TEST(WeaveCommandTest, TestGcmCommandCompletion) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  const unsigned kCommandCount = 3.0 * IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT;
  TestCommandQueue cmdq = TestCommandQueue::BuildWithSize(kCommandCount);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  daemon.RunUntilInactive();

  // After the initial empty command queue, return what hasn't been acked.
  TestHttpcCommandQueueResponse queue_response(&cmdq);
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillRepeatedly(Return(&queue_response));

  // We notify the first chunk of commands that will overflow the command queue
  // and hold the rest until later to verify mixed gcm/command queue sequencing.
  const int kGcmBorder = kCommandCount / 2;
  ASSERT_GT(kGcmBorder, IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT);

  TestHttpcJsonResponse patch_success(R"'({})'");
  TestHttpcJsonResponse ack_success(R"'({})'");
  // We will pause the execution of an early command to verify that future gcm
  // notifications do not re-order the execution when space is available.
  const int kPauseTarget = IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT - 4;
  TestHttpcJsonResponse paused_patch_success(R"'({})'");
  paused_patch_success.Pause();

  // TODO(jmccullough): Acks should come after command execution, and not all at
  // once.
  for (int i = 0; i < kGcmBorder; ++i) {
    const TestCommand& cmd = cmdq.commands()[i];
    std::string msg_id = std::string("msg_") + cmd.id();

    gcm_connect_response.AddChunk(BuildGcmCommandChunk(cmd.ToString(), msg_id));
    EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                            GcmAckPayload(msg_id)))
        .WillOnce(Return(&ack_success));
  }

  // Only verify the sequence of the command results.
  {
    InSequence seq;
    for (unsigned i = 0; i < kCommandCount; ++i) {
      const TestCommand& cmd = cmdq.commands()[i];
      // When the test_httpc receives the response, we pass the state update to
      // the test command queue to record the ack, and then return the desired
      // result.
      EXPECT_CALL(daemon.httpc(),
                  GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), _))
          .WillOnce(DoAll(
              WithArgs<1>(Invoke(&cmdq, &TestCommandQueue::SetStateFromUpdate)),
              Return(i == kPauseTarget ? &paused_patch_success
                                       : &patch_success)))
          .RetiresOnSaturation();
    }
  }

  EXPECT_EQ(kCommandCount, cmdq.CountActiveCommands());
  daemon.RunUntilInactive();

  for (unsigned i = kGcmBorder; i < kCommandCount; ++i) {
    const TestCommand& cmd = cmdq.commands()[i];
    std::string msg_id = std::string("msg_") + cmd.id();
    gcm_connect_response.AddChunk(BuildGcmCommandChunk(cmd.ToString(), msg_id));
    EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                            GcmAckPayload(msg_id)))
        .WillOnce(Return(&ack_success));
  }
  daemon.RunUntilInactive();
  // After unblocking the paused target, the command queue and gcm should
  // resolve everything in order.
  paused_patch_success.Resume();
  daemon.RunUntilInactive();

  EXPECT_EQ(0U, cmdq.CountActiveCommands());
}

TEST(WeaveCommandTest, TestUnNotifiedCommandCompletion) {
  // If we are missing notifications at the start, we should still complete all
  // of the commands in the queue.
  TestDaemon daemon;
  daemon.FakeGcmRegister();
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  const unsigned kCommandCount = 2.0 * IOTA_WEAVE_LOCAL_COMMAND_BUFFER_COUNT;
  TestCommandQueue cmdq = TestCommandQueue::BuildWithSize(kCommandCount);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcCommandQueueResponse queue_response(&cmdq);
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillRepeatedly(Return(&queue_response));

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestHttpcJsonResponse patch_success(R"'({})'");
  TestHttpcJsonResponse ack_success(R"'({})'");

  // Only verify the sequence of the command results.
  InSequence seq;
  for (const TestCommand& cmd : cmdq.commands()) {
    // When the test_httpc receives the response, we pass the state update to
    // the test command queue to record the ack, and then return the desired
    // result.
    EXPECT_CALL(daemon.httpc(),
                GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), _))
        .WillOnce(DoAll(
            WithArgs<1>(Invoke(&cmdq, &TestCommandQueue::SetStateFromUpdate)),
            Return(&patch_success)))
        .RetiresOnSaturation();
  }
  EXPECT_EQ(kCommandCount, cmdq.CountActiveCommands());
  daemon.RunUntilInactive();
  EXPECT_EQ(0U, cmdq.CountActiveCommands());
}

TEST(WeaveCommandTest, CommandQueueDispatchRequestErrorResponse) {
  TestDaemon daemon;
  // This test uses polling to deliver the same command twice.
  daemon.FakeGcmDisable();

  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestCommand cmd = TestCommand::BuildOnOff("SOME_COMMAND_ID");

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&error_response));

  std::string expected = CompactJson(R"'({
                                     "id" : "SOME_COMMAND_ID",
                                     "state" : "done"
  })'");

  // Patch request should not be called since the previous request returned an
  // error.
  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), expected))
      .Times(0);

  // The device polls the queue, dispatches the command, and patches the command
  // status.
  daemon.RunUntilInactive();

  // Command queue poll should back off.
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));

  // Advance time by 1 second past the backoff interval.
  daemon.time().AdvanceTime(2);

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&error_response));
  daemon.RunOnce();
}

TEST(WeaveCommandTest, CommandQueueRequestErrorResponse) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse non_empty_command_queue(kDefaultCommandQueue);

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&non_empty_command_queue));

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          StartsWith(kDefaultCommandUrl), _))
      .WillOnce(Return(&error_response));

  daemon.RunUntilInactive();

  // Advance time to test retry of the failed patch command.
  daemon.time().AdvanceTime(5);

  TestHttpcJsonResponse patch_result("");
  std::string expected = CompactJson(R"'({
                                     "id" : "fe6b7b41e-b228-ef70-3c45-51f560f62826",
                                     "state" : "done"
})'");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, StartsWith(kDefaultCommandUrl),
                          expected))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

TEST(WeaveCommandTest, CommandResponseSerializationError) {
  auto test_state = [](IotaJsonValue* value) {
    *value = iota_json_string("test");
    return true;
  };
  auto dispatch = [](IotaTraitCommandContext*, IotaBuffer* result) {
    std::string long_str(
        IOTA_WEAVE_COMMAND_RESULT_SIZE - 3 /* space for json quotes and \0. */,
        'a');
    IotaJsonValue long_json_str = iota_json_string(long_str.c_str());
    assert(iota_json_encode_value(&long_json_str, result));
    return kIotaStatusSuccess;
  };
  LambdaTestTrait tt("foo", test_state, dispatch);
  TestDaemon daemon(
      [&tt]() { return std::vector<IotaTrait*>{tt.CreateTrait()}; });
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse empty_hello_response(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultHelloUrl, _))
      .WillOnce(Return(&empty_hello_response));

  daemon.RunOnce();

  // Set the scratch capacity to slightly lower than the length of the encoded
  // command result (command result len = 31 bytes, error message is 21 bytes).
  daemon.SetWeaveScratchBufferCapacity(67);

  TestHttpcJsonResponse non_empty_command_queue(
      TestCommandQueue({TestCommand("cmd1", "foo", "dont.Care", {}, "queued")})
          .ToString());

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&non_empty_command_queue));

  // State encoding will fail because of the small scratch buffer.

  // Update the command that we were notified about.
  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, IOTA_WEAVE_URL "/commands/cmd1",
                          ::testing::HasSubstr("aborted")))
      .WillOnce(Return(&patch_result));
  daemon.RunUntilInactive();
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
