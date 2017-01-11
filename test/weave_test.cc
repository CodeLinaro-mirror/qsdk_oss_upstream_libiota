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

#include "gtest/gtest.h"
#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "src/cloud/gcm_state_machine.h"
#include "src/cloud/gcm_ack_queue.h"
#include "src/cloud/weave.h"
#include "src/cloud/weave_register.h"
#include "src/cloud/weave_oauth.h"
#include "src/cloud/weave_dispatch.h"
#include "src/cloud/weave_state_machine.h"
#include "src/schema/command_context.h"
#include "test/buffer_util.h"
#include "test/gcm_util.h"
#include "test/json_util.h"
#include "test/string_util.h"
#include "test/test_command.h"
#include "test/test_daemon.h"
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

static void CheckPollingIntervals(TestDaemon* daemon) {
  // Test past the 300 second max interval
  for (int i = 1; i < 512; i = i * 2) {
    EXPECT_EQ(daemon->cloud()->cmdq_fsm.cmdq_fetch_state,
              kIotaWeaveCloudCommandQueueFetchStateComplete);

    unsigned int polling_interval = (i < 300) ? i : 300;
    unsigned int polling_interval_middle = polling_interval / 2;

    daemon->time().AdvanceTime(polling_interval_middle);
    EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon->cloud()));

    daemon->time().AdvanceTime(polling_interval - polling_interval_middle + 1);
    EXPECT_TRUE(iota_weave_cloud_should_poll_command_queue(daemon->cloud()));
    daemon->RunUntilInactive();
  }
}

TEST(WeaveTest, GcmConnectionDraining) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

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

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  // The device performs a no-op on subsequent empty responses.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));
  daemon.RunUntilInactive();

  // Add a CONNECTION_DRAINING message from GCM.
  gcm_connect_response.AddChunk(BuildGcmChunk(CompactJson(R"'({
      "message_type": "control",
      "control_type": "CONNECTION_DRAINING"
    })'")));

  // The device will reconnect to GCM when it gets the CONNECTION_DRAINING
  // message.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));
  daemon.RunUntilInactive();
}

TEST(WeaveTest, GcmRegisterRequestError) {
  TestDaemon daemon;

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillRepeatedly(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillRepeatedly(Return(&server_state));

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, _, _))
      .WillRepeatedly(Return(&error_response));

  daemon.RunUntilInactive();

  EXPECT_TRUE(iota_gcm_state_should_register(&daemon.cloud()->gcm_fsm));

  CheckPollingIntervals(&daemon);
  daemon.time().AdvanceTime(32);

  TestHttpcJsonResponse gcm_register_response(TestDaemon::GcmRegistrationToken(TestDaemon::kTestGcmRegistrationId));
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, StartsWith(kGcmSubscribeUrl), _))
      .WillOnce(Return(&gcm_register_response));

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillRepeatedly(Return(&empty_command_queue));

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultDeviceStateUrl, _))
      .WillRepeatedly(Return(&server_state));

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillRepeatedly(Return(&gcm_connect_response));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_gcm_state_should_register(&daemon.cloud()->gcm_fsm));
  EXPECT_EQ(daemon.cloud()->gcm_backoff.backoff_count, 0);

  daemon.FakeGcmReset();

  TestHttpcAuthFailureResponse auth_failure_response;
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, _, _))
      .WillOnce(Return(&auth_failure_response));

  daemon.RunUntilInactive();

  EXPECT_TRUE(iota_gcm_state_should_register(&daemon.cloud()->gcm_fsm));
}

TEST(WeaveTest, GcmConnectionRequestError) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillRepeatedly(Return(&server_state));

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillRepeatedly(Return(&error_response));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillRepeatedly(Return(&empty_command_queue));

  daemon.RunUntilInactive();

  EXPECT_TRUE(iota_gcm_state_should_connect(&daemon.cloud()->gcm_fsm,
                                            daemon.cloud()->providers->time));

  CheckPollingIntervals(&daemon);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  daemon.time().AdvanceTime(32);
  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_gcm_state_should_connect(&daemon.cloud()->gcm_fsm,
                                             daemon.cloud()->providers->time));
  EXPECT_EQ(daemon.cloud()->gcm_backoff.backoff_count, 0);

  daemon.FakeGcmRegister();

  TestHttpcAuthFailureResponse auth_failure_response;
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&auth_failure_response));

  daemon.RunUntilInactive();

  EXPECT_TRUE(iota_gcm_state_should_register(&daemon.cloud()->gcm_fsm));
}

TEST(WeaveTest, GcmWeaveNotificationToAckRequestError) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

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

  // Force queue synchronization.
  daemon.FakeGcmSynchronization();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  // Add a Weave notification message from GCM.
  gcm_connect_response.AddChunk(BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM").ToString(),
      "0:1462829773509639%00000d49f9fd7ecd"));

  TestHttpcRequestErrorResponse error_response;
  // Error response to a gcm ack request.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                          "message_id=0%3A1462829773509639%2500000d49f9fd7ecd&"
                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&error_response));

  // Update the command that we were notified about.
  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/TEST_COMMAND_ID_FROM_GCM",
                                          _))
      .WillOnce(Return(&patch_result));
  daemon.RunUntilInactive();

  // Set a success response for ack which is attempted on a retry.
  TestHttpcJsonResponse ack_success("{}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                          "message_id=0%3A1462829773509639%2500000d49f9fd7ecd&"
                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));
  // Force a retry.
  daemon.time().AdvanceTime(1);

  daemon.RunUntilInactive();
}

TEST(WeaveTest, GcmDuplicateWeaveNotification) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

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

  // Force queue synchronization.
  daemon.FakeGcmSynchronization();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  // Add a Weave notification message from GCM.
  gcm_connect_response.AddChunk(BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM").ToString(),
      "0:1462829773509639%00000d49f9fd7ecd"));

  // Set a success response for ack which is attempted on a retry.
  TestHttpcJsonResponse ack_success("{}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                          "message_id=0%3A1462829773509639%2500000d49f9fd7ecd&"
                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));

  // Update the command that we were notified about.
  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/TEST_COMMAND_ID_FROM_GCM",
                                          _))
      .WillOnce(Return(&patch_result));
  daemon.RunUntilInactive();

  // Add duplicate Weave notification followed by new Weave notification.
  gcm_connect_response.AddChunk(BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM").ToString(),
      "0:1462829773509639%00000d49f9fd7ecd"));

  daemon.RunUntilInactive();
  EXPECT_FALSE(iota_gcm_ack_state_should_ack(daemon.cloud()->gcm_ack_queue));

  gcm_connect_response.AddChunk(BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM_").ToString(),
      "0:1462829773509639%00000d50f9fd7ecd"));

  // Add Weave notification with previously used id.
  gcm_connect_response.AddChunk(BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM").ToString(),
      "0:1462829773509639%00000d49f9fd7ecd"));

  // Update the command that we were notified about.
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/TEST_COMMAND_ID_FROM_GCM_",
                                          _))
      .WillOnce(Return(&patch_result));

  // Expect that we only ack the new command, and drop the old command.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                          "message_id=0%3A1462829773509639%2500000d50f9fd7ecd&"
                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));

  daemon.RunUntilInactive();
  EXPECT_FALSE(iota_gcm_ack_state_should_ack(daemon.cloud()->gcm_ack_queue));
}

TEST(WeaveTest, GcmWeaveNotificationToAck) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcJsonResponse ack_success("{}");

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  // Force queue synchronization.
  daemon.FakeGcmSynchronization();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  // Add a Weave notification message from GCM.
  gcm_connect_response.AddChunk(BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM").ToString(),
      "0:1462829773509639%00000d49f9fd7ecd"));

  // The device will ack the GCM message.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                          "message_id=0%3A1462829773509639%2500000d49f9fd7ecd&"
                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));

  // Update the command that we were notified about.
  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/TEST_COMMAND_ID_FROM_GCM",
                                          _)).WillOnce(Return(&patch_result));
  daemon.RunUntilInactive();

  // Add an invalid Weave notification message from GCM.
  std::string invalid_gcm_message = CompactJson(R"'({
      "category": "js",
      "collapse_key": "do_not_collapse",
      "data": [
          {
              "key": "invalid",
              "value": "invalid",
          }
      ],
      "message_id": "0:1462829773509639%00000d49f9fd7ece",
      "sent": 1462829773506,
      "time_to_live": 299
    })'");
  gcm_connect_response.AddChunk(BuildGcmChunk(invalid_gcm_message));
  // The device will ack the GCM message.
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl, _))
      .WillOnce(Return(&ack_success));
  // But the device won't take any other action, such as fetching the command
  // queue.
  daemon.RunUntilInactive();

  // Add a degenerate Weave notification message from GCM that doesn't have a
  // data field.
  std::string no_data_gcm_message = CompactJson(R"'({
      "category": "js",
      "collapse_key": "do_not_collapse",
      "message_id": "0:1462829773509639%00000d49f9fd7ecf",
      "sent": 1462829773506,
      "time_to_live": 299
    })'");
  gcm_connect_response.AddChunk(BuildGcmChunk(no_data_gcm_message));
  // The device will ack the GCM message.
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl, _))
      .WillOnce(Return(&ack_success));
  // But the device won't take any other action, such as fetching the command
  // queue.
  daemon.RunUntilInactive();

  // Add an invalid message on the GCM stream.
  gcm_connect_response.AddChunk(std::string("invalid"));
  // The device will fail to parse the message, and should disconnect.
  daemon.RunUntilInactive();

  // GCM closed without drain, so we should backoff.
  EXPECT_NE(0, daemon.cloud()->gcm_backoff.next_retry_ticks);
}

TEST(WeaveTest, GcmAckOneMessageAtATime) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcJsonResponse ack_success("{}");

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  // Force queue synchronization.
  daemon.FakeGcmSynchronization();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  // Add three messages over GCM.
  gcm_connect_response.AddChunk(BuildGcmChunk(CompactJson(R"'({
      "message_id": "message_id_1",
    })'")));
  gcm_connect_response.AddChunk(BuildGcmChunk(CompactJson(R"'({
      "message_id": "message_id_2",
    })'")));
  gcm_connect_response.AddChunk(BuildGcmChunk(CompactJson(R"'({
      "message_id": "message_id_3",
    })'")));

  // We ack the first GCM message, but wait to ack the rest until we get the
  // response. Without the ack queue, we would send all three ack requests
  // in one RunOnce() call.
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                          "message_id=message_id_1&"
                                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));
  daemon.RunOnce();

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                          "message_id=message_id_2&"
                                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));
  daemon.RunOnce();

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                          "message_id=message_id_3&"
                                          "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&ack_success));

  daemon.RunUntilInactive();
}

TEST(WeaveTest, SplitNotification) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();
  daemon.FakeGcmSynchronization();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  const int kSplitOffset1 = 12;
  const std::string kGcmId1 = "gcm_message_id1";
  const std::string kNotification1 = BuildGcmCommandChunk(
      TestCommand::BuildOnOff("TEST_COMMAND_ID_FROM_GCM").ToString(), kGcmId1);

  const int kSplitOffset2 = 1;
  const std::string kGcmId2 = "gcm_message_id2";
  const std::string kNotification2 = BuildGcmCommandChunk(
      TestCommand::BuildOnOff("ANOTHER_TEST_COMMAND_ID_FROM_GCM").ToString(),
      kGcmId2);

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcJsonResponse ack_success("{}");

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  // Send the first part of a message initially.
  gcm_connect_response.AddChunk(kNotification1.substr(0, kSplitOffset1));

  daemon.RunUntilInactive();

  // Then the remainder plus a little of the second message.
  gcm_connect_response.AddChunk(kNotification1.substr(kSplitOffset1));
  gcm_connect_response.AddChunk(kNotification2.substr(0, kSplitOffset2));

  // The device will ack the first GCM message.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                  StringPrintf("message_id=%s&token=TEST_GCM_REGISTRATION_ID",
                               kGcmId1.c_str())))
      .WillOnce(Return(&ack_success));

  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/TEST_COMMAND_ID_FROM_GCM",
                                          _))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();

  // Now send the remainder of the second message and verify it is acked and
  // executed.
  gcm_connect_response.AddChunk(kNotification2.substr(kSplitOffset2));

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                  StringPrintf("message_id=%s&token=TEST_GCM_REGISTRATION_ID",
                               kGcmId2.c_str())))
      .WillOnce(Return(&ack_success));

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          "https://www.googleapis.com/weave/v1/"
                          "commands/ANOTHER_TEST_COMMAND_ID_FROM_GCM",
                          _))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

TEST(WeaveTest, GcmReconnectAfterConnectionLoss) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse first_stream;
  first_stream.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&first_stream))
      .RetiresOnSaturation();

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  daemon.SetConnected(false);
  daemon.RunUntilInactive();

  // The undrained close should cause a backoff.
  EXPECT_NE(0, daemon.cloud()->gcm_backoff.next_retry_ticks);

  daemon.time().AdvanceTime(10);
  daemon.SetConnected(true);

  TestHttpcStreamingTextHtmlResponse second_stream;
  second_stream.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&second_stream))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();

  // The successful chunk delivery should reset the backoff.
  EXPECT_EQ(0, daemon.cloud()->gcm_backoff.next_retry_ticks);
}

TEST(WeaveTest, GcmReconnectAfterDrainlessDisconnect) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse first_stream;
  first_stream.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&first_stream))
      .RetiresOnSaturation();

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  first_stream.Close();
  daemon.RunUntilInactive();

  daemon.time().AdvanceTime(10);

  TestHttpcStreamingTextHtmlResponse second_stream;
  second_stream.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&second_stream))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
}

TEST(WeaveTest, GcmDeviceDeletedNotifcation) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcJsonResponse ack_success("{}");

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  // Force queue synchronization.
  daemon.FakeGcmSynchronization();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_STREQ(daemon.settings()->device_id, TestDaemon::kTestDeviceId);
  EXPECT_STREQ(daemon.settings()->oauth2_refresh_token,
               TestDaemon::kTestOAuthRefreshToken);
  std::string device_deleted_gcm_message = CompactJson(R"'({
      "category": "js",
      "collapse_key": "do_not_collapse",
      "data": [
          {
              "key": "notification",
              "value": "{\"kind\":\"weave#notification\",
              \"type\":\"DEVICE_DELETED\",
              \"deviceId\":\"TEST_DEVICE_ID\"}",
          }
      ],
      "message_id": "0:1466444322807000%00000d49f9fd7ece",
      "from": "800881107874",
      "time_to_live": 300
    })'");
  gcm_connect_response.AddChunk(BuildGcmChunk(device_deleted_gcm_message));
  daemon.RunUntilInactive();

  // The settings have been wiped out.
  EXPECT_STREQ(daemon.settings()->device_id, "");
  EXPECT_STREQ(daemon.settings()->oauth2_refresh_token, "");
}

TEST(WeaveTest, GcmDeviceDeletedNotificationWrongDeviceId) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&gcm_connect_response));

  TestHttpcJsonResponse ack_success("{}");

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  // Force queue synchronization.
  daemon.FakeGcmSynchronization();

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_STREQ(daemon.settings()->device_id, TestDaemon::kTestDeviceId);
  EXPECT_STREQ(daemon.settings()->oauth2_refresh_token,
               TestDaemon::kTestOAuthRefreshToken);

  // Send the wrong device ID.
  std::string wrong_device_deleted_gcm_message = CompactJson(R"'({
      "category": "js",
      "collapse_key": "do_not_collapse",
      "data": [
          {
              "key": "notification",
              "value": "{\"kind\":\"weave#notification\",
              \"type\":\"DEVICE_DELETED\",
              \"deviceId\":\"WRONG_DEVICE_ID\"}",
          }
      ],
      "message_id": "0:1466444322807000%00000d49f9fd7ecd",
      "from": "800881107873",
      "time_to_live": 300
    })'");
  gcm_connect_response.AddChunk(
      BuildGcmChunk(wrong_device_deleted_gcm_message));
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl, _))
      .WillOnce(Return(&gcm_connect_response));
  daemon.RunUntilInactive();

  // The settings don't change.
  EXPECT_STREQ(daemon.settings()->device_id, TestDaemon::kTestDeviceId);
  EXPECT_STREQ(daemon.settings()->oauth2_refresh_token,
               TestDaemon::kTestOAuthRefreshToken);
}

TEST(WeaveTest, GcmReconnectAfterTruncatedResponse) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcStreamingTextHtmlResponse first_stream;
  first_stream.AddChunk(BuildGcmChunk("{}"));
  first_stream.Truncate();
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&first_stream))
      .RetiresOnSaturation();

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  daemon.time().AdvanceTime(1);

  TestHttpcStreamingTextHtmlResponse second_stream;
  second_stream.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillOnce(Return(&second_stream))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
}

TEST(WeaveTest, CommandQueuePolling) {
  TestDaemon daemon;

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // Expect initial command queue fetch.
  EXPECT_TRUE(
      iota_weave_cloud_should_get_initial_command_queue(daemon.cloud()));
  // But not necessarily a poll query.
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  // Fail the GCM registration
  TestHttpcTransportErrorResponse gcm_registration_error;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmSubscribeUrl, _))
      .WillRepeatedly(Return(&gcm_registration_error));

  daemon.RunUntilInactive();

  // Initial fetch complete.
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));

  // Advancing by one should not trigger a new poll.
  daemon.time().AdvanceTime(1);
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));
  daemon.RunUntilInactive();

  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  // Advancing by the first polling interval should trigger another poll.
  daemon.time().AdvanceTime(1);

  EXPECT_TRUE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));
  daemon.RunUntilInactive();
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));
}

TEST(WeaveTest, FullStateEncodingTest) {
  TestDaemon daemon;

  TestBuffer result;
  EXPECT_EQ(kIotaStatusSuccess, iota_weave_cloud_encode_full_device_definition(
                                    daemon.cloud(), &result.buf()));

  EXPECT_EQ(TestDaemon::FullDeviceUpdate(), CompactJson(result.ToString()));
}

TEST(WeaveTest, StateUpdateTest) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl,
                          TestDaemon::FullDeviceUpdate()))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  GoogOnOff_State* onoff_state = GoogOnOff_get_state(daemon.on_off());
  IOTA_MAP_SET(onoff_state, state, GoogOnOff_ON_OFF_STATE_OFF);

  // Verify that only the on off state is propagated.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultDevicePatchStateUrl,
                          TestDaemon::OnOffPatchStateUpdate(
                              GoogOnOff_ON_OFF_STATE_OFF)))
      .Times(1)
      .WillRepeatedly(Return(&server_state));

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Setting the device to the same state should not trigger an update.
  IOTA_MAP_SET(onoff_state, state, GoogOnOff_ON_OFF_STATE_OFF);
  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Setting it back to ON should.
  IOTA_MAP_SET(onoff_state, state, GoogOnOff_ON_OFF_STATE_ON);

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));
}

TEST(WeaveTest, TwoPatchesInPatchStateTest) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl,
                          TestDaemon::FullDeviceUpdate()))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Set brightness and on-off state
  GoogOnOff_State* onoff_state = GoogOnOff_get_state(daemon.on_off());
  GoogBrightness_State* brightness_state =
      GoogBrightness_get_state(daemon.brightness());
  IOTA_MAP_SET(brightness_state, brightness, 0.2);
  IOTA_MAP_SET(onoff_state, state, GoogOnOff_ON_OFF_STATE_OFF);

  // Verify that both on off and brightness state is propagated in a single
  // patchState message.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kDefaultDevicePatchStateUrl,
                          TestDaemon::OnOffBrightnessPatchStateUpdate(
                              GoogOnOff_ON_OFF_STATE_OFF, brightness_state)))
      .Times(1)
      .WillRepeatedly(Return(&server_state));

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));
}

TEST(WeaveTest, LargeFullStateUpdateFailure) {
  TestDaemon daemon;

  // Force a large update that will fail the first update.
  daemon.SetMaximalGoogDeviceState();
  // Shrink the buffer to ensure an overflow.
  daemon.SetWeaveScratchBufferCapacity(16);

  // Start a daemon with a long-lived oauth token.
  daemon.FakeGcmConnect();
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Verify that this terminates.
  daemon.RunUntilInactive();

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));
}

TEST(WeaveTest, LargePartialStateUpdateFailure) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl,
                          TestDaemon::FullDeviceUpdate()))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Set the device state to be too big to serialize.  This update should fail
  // and we want to ensure that the system is in a
  // state-update-failing-but-servicable state.
  daemon.SetMaximalGoogDeviceState();
  // Shrink the buffer to ensure an overflow.
  daemon.SetWeaveScratchBufferCapacity(16);

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Verify that this terminates.
  daemon.RunUntilInactive();

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));
}

TEST(WeaveTest, BackoffOAuth) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() - 1000);

  // Verify calls happen in specified order.
  InSequence seq;

  // Fail the OAuth refresh attempt
  TestHttpcTransportErrorResponse transport_error;
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&transport_error))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
  // Verify backoff because there should be no new queries until time advances.
  daemon.RunUntilInactive();

  // Success response for OAuth.
  TestHttpcJsonResponse token_response(kDefaultOAuthToken);
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response))
      .RetiresOnSaturation();

  // Initial state update.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  // Initial command queue.
  TestHttpcJsonResponse empty_command_queue("{}");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  daemon.time().AdvanceTime(1);
  daemon.RunUntilInactive();
}

TEST(WeaveTest, BackoffStateUpdate) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 1000);

  // Verify calls happen in specified order.
  InSequence seq;

  TestHttpcTransportErrorResponse transport_error;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&transport_error))
      .RetiresOnSaturation();

  // Empty command queue.  Will be fetched even if the state backs off.
  TestHttpcJsonResponse empty_command_queue("{}");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
  // Verify backoff because there should be no new queries until time advances.
  daemon.RunUntilInactive();

  // Initial state update.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.time().AdvanceTime(1);
  daemon.RunUntilInactive();
}

TEST(WeaveTest, BackoffCommandQueue) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 1000);

  // Verify calls happen in specified order.
  InSequence seq;

  // Initial state update.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  // Fail the first command queue query.
  TestHttpcTransportErrorResponse transport_error;
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&transport_error))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
  // Verify backoff because there should be no new queries until time advances.
  daemon.RunUntilInactive();

  // Initial command queue.
  TestHttpcJsonResponse empty_command_queue("{}");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue))
      .RetiresOnSaturation();

  daemon.time().AdvanceTime(1);
  daemon.RunUntilInactive();
}

TEST(WeaveTest, BackoffCommandResults) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // Verify calls happen in specified order.
  InSequence seq;

  // Initial state update.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  // Initial command queue with command.
  TestHttpcJsonResponse non_empty_command_queue(kDefaultCommandQueue);
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&non_empty_command_queue));

  // Failure to update command state.
  TestHttpcTransportErrorResponse transport_error;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, _))
      .WillOnce(Return(&transport_error))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
  // Verify backoff because there should be no new queries until time advances.
  daemon.RunUntilInactive();

  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, _))
      .WillOnce(Return(&patch_result));

  daemon.time().AdvanceTime(1);
  daemon.RunUntilInactive();
}

TEST(WeaveTest, StateFailureToFullUpdate) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 1000);

  // Verify calls happen in specified order.
  InSequence seq;

  // Initial state update.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state))
      .RetiresOnSaturation();

  // Empty command queue.
  TestHttpcJsonResponse empty_command_queue("{}");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  // Run through the initial state updates.
  daemon.RunUntilInactive();

  // Trigger an on state update by toggling back to the default state so we can
  // re-use the default full state update string.
  IOTA_MAP_SET(GoogOnOff_get_state(daemon.on_off()), state,
               GoogOnOff_ON_OFF_STATE_OFF);
  IOTA_MAP_SET(GoogOnOff_get_state(daemon.on_off()), state,
               GoogOnOff_ON_OFF_STATE_ON);

  // Return a fatal response to the state update.
  TestHttpcFatalResponse fatal_response;
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost, kDefaultDevicePatchStateUrl,
                  TestDaemon::OnOffPatchStateUpdate(GoogOnOff_ON_OFF_STATE_ON)))
      .WillOnce(Return(&fatal_response))
      .RetiresOnSaturation();

  // Run the state update.
  daemon.RunUntilInactive();
  // Verify backoff because there should be no new queries until time advances.
  daemon.RunUntilInactive();

  // After the backoff, return a valid state response.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.time().AdvanceTime(1);
  daemon.RunUntilInactive();
}

TEST(WeaveTest, GcmQueueSynchronization) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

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

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_TRUE(daemon.cloud()->gcm_fsm.queue_desynchronized);

  TestCommandQueue cmdq1({TestCommand::BuildOnOff("one")});

  TestHttpcCommandQueueResponse queue_response(&cmdq1);
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&queue_response));

  // To keep the complexity of the completion code low, we don't note
  // resynchronization until the next notification arrives.
  TestHttpcJsonResponse patch_success(R"'({})'");
  TestHttpcJsonResponse ack_success(R"'({})'");

  // TODO(jmccullough): Acks should come after command execution, and not all at
  // once.
  for (const TestCommand& cmd : cmdq1.commands()) {
    std::string msg_id = std::string("msg_") + cmd.id();
    gcm_connect_response.AddChunk(BuildGcmCommandChunk(cmd.ToString(), msg_id));
    EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                            GcmAckPayload(msg_id)))
        .WillOnce(Return(&ack_success));
    EXPECT_CALL(daemon.httpc(),
                GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), _))
        .WillOnce(DoAll(
            WithArgs<2>(Invoke(&cmdq1, &TestCommandQueue::SetStateFromUpdate)),
            Return(&patch_success)))
        .RetiresOnSaturation();
  }

  daemon.RunUntilInactive();

  EXPECT_TRUE(daemon.cloud()->gcm_fsm.queue_desynchronized);

  // When the second command is notified, it should observe the queue is
  // synchronized and dispatch from the notification.
  // Note: we do not add a new command queue query expectation.
  for (const TestCommand& cmd : {TestCommand::BuildOnOff("two")}) {
    std::string msg_id = std::string("msg_") + cmd.id();
    gcm_connect_response.AddChunk(BuildGcmCommandChunk(cmd.ToString(), msg_id));
    EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kGcmAckUrl,
                                            GcmAckPayload(msg_id)))
        .WillOnce(Return(&ack_success));
    EXPECT_CALL(daemon.httpc(),
                GetResponse(kIotaHttpMethodPatch, cmd.GetUrl(), _))
        .WillOnce(Return(&patch_success))
        .RetiresOnSaturation();
  }

  daemon.RunUntilInactive();
  EXPECT_FALSE(daemon.cloud()->gcm_fsm.queue_desynchronized);
}

typedef std::vector<std::pair<int, IotaWeaveEventData>>
    WeaveEventCallbackVector;
static void weave_callback_(IotaWeaveCloudEventType event_type,
                            IotaWeaveEventData* event_callback_weave_data,
                            void* event_callback_user_data) {
  if (!event_callback_user_data) {
    return;
  }
  WeaveEventCallbackVector* weave_event_callbacks =
      (WeaveEventCallbackVector*)event_callback_user_data;
  if (event_callback_weave_data) {
    weave_event_callbacks->push_back(
        std::make_pair(event_type, *event_callback_weave_data));
  } else {
    IotaWeaveEventData event_data;
    weave_event_callbacks->push_back(std::make_pair(event_type, event_data));
  }
}

TEST(WeaveTest, OnlineStatusEventCallback) {
  WeaveEventCallbackVector weave_event_callbacks;

  TestDaemon daemon;
  iota_weave_cloud_set_event_callback(daemon.cloud(), weave_callback_,
                                      &weave_event_callbacks);

  daemon.FakeGcmRegister();
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);
  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  gcm_connect_response.AddChunk(BuildGcmChunk("{}"));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet,
                  BuildGcmConnectUrl(TestDaemon::kTestGcmRegistrationId), _))
      .WillRepeatedly(Return(&gcm_connect_response));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, StartsWith(kDefaultCommandQueueUrl), _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));
  daemon.RunUntilInactive();
  daemon.FakeGcmConnect();
  daemon.RunUntilInactive();

  iota_gcm_state_set_disconnected(&daemon.cloud()->gcm_fsm);
  daemon.RunUntilInactive();

  // Verify that the online callback  was sent.
  ASSERT_EQ(weave_event_callbacks.size(), (size_t)2);
  EXPECT_EQ(weave_event_callbacks[0].first,
            kIotaWeaveCloudOnlineStatusChangedEvent);
  IotaWeaveEventData event_data = weave_event_callbacks[0].second;
  EXPECT_TRUE(event_data.online_status_changed.online);
  EXPECT_EQ(weave_event_callbacks[1].first,
            kIotaWeaveCloudOnlineStatusChangedEvent);
  event_data = weave_event_callbacks[1].second;
  EXPECT_FALSE(event_data.online_status_changed.online);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
