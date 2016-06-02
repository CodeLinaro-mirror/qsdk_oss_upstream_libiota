// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "src/cloud/weave.h"
#include "src/cloud/weave_register.h"
#include "src/cloud/weave_oauth.h"
#include "src/cloud/weave_dispatch.h"
#include "src/cloud/weave_state_machine.h"
#include "src/trait/command_context.h"
#include "test/buffer_util.h"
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

std::string BuildGcmConnectUrl(const char* id) {
  return StringPrintf("https://fcm.googleapis.com/fcm/bind?token=%s", id);
}

std::string BuildGcmChunk(std::string gcm_payload) {
  return StringPrintf(
      "%d\n[[0,[%s]]]",
      (int)gcm_payload.length() + 8,  // for the surrounding brackets, etc.
      gcm_payload.c_str());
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  // Add a Weave notification message from GCM.
  std::string gcm_message_json_payload = CompactJson(R"'({
      "category": "js",
      "collapse_key": "do_not_collapse",
      "data": [
          {
              "key": "notification",
              "value": "{
                  \"kind\":\"weave#notification\",
                  \"type\":\"COMMAND_CREATED\",
                  \"commandId\":\"TEST_COMMAND_ID_FROM_GCM\",
                  \"deviceId\":\"TEST_DEVICE_ID\",
                  \"command\":{
                      \"kind\":\"weave#command\",
                      \"id\":\"TEST_COMMAND_ID_FROM_GCM\",
                      \"deviceId\":\"TEST_DEVICE_ID\",
                      \"creatorEmail\":\"user@example.com\",
                      \"component\":\"powerSwitch\",
                      \"name\":\"onOff.setConfig\",
                      \"parameters\":{
                          \"state\":\"off\"},
                      \"state\":\"queued\",
                      \"error\":{
                          \"arguments\":[]},
                      \"creationTimeMs\":\"1463771128153\",
                      \"expirationTimeMs\":\"1463771428153\",
                      \"expirationTimeoutMs\":\"300000\"}}"
          }
      ],
      "message_id": "0:1462829773509639%00000d49f9fd7ecd",
      "sent": 1462829773506,
      "time_to_live": 299
    })'");
  // The chunk format is the length, a newline, then the JSON payload.
  // TODO(mcolagrosso): Add a helper that automatically computes the length and
  // adds the chunk in the right format.
  gcm_connect_response.AddChunk(BuildGcmChunk(gcm_message_json_payload));

  // The device will ack the GCM message.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost, "https://fcm.googleapis.com/fcm/ack",
                  "message_id=0%3A1462829773509639%2500000d49f9fd7ecd&"
                  "token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&gcm_connect_response));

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
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost, "https://fcm.googleapis.com/fcm/ack", _))
      .WillOnce(Return(&gcm_connect_response));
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
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost, "https://fcm.googleapis.com/fcm/ack", _))
      .WillOnce(Return(&gcm_connect_response));
  // But the device won't take any other action, such as fetching the command
  // queue.
  daemon.RunUntilInactive();

  // Add an invalid message on the GCM stream.
  gcm_connect_response.AddChunk(std::string("invalid"));
  // The device will ignore the invalid message.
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  daemon.SetConnected(false);
  daemon.RunUntilInactive();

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
}

TEST(WeaveTest, GcmProcessMultipleIncomingCommands) {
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

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));
  daemon.RunUntilInactive();

  std::string gcm_message_json_payload_template(CompactJson(R"'({
      "data": [
          {
              "key": "notification",
              "value": "{
                  \"kind\":\"weave#notification\",
                  \"type\":\"COMMAND_CREATED\",
                  \"commandId\":\"%s\",
                  \"deviceId\":\"TEST_DEVICE_ID\",
                  \"command\":{
                      \"kind\":\"weave#command\",
                      \"id\":\"%s\",
                      \"deviceId\":\"TEST_DEVICE_ID\",
                      \"creatorEmail\":\"user@example.com\",
                      \"component\":\"powerSwitch\",
                      \"name\":\"onOff.setConfig\",
                      \"parameters\":{
                          \"state\":\"off\"},
                      \"state\":\"queued\",
                      \"error\":{
                          \"arguments\":[]},
                      \"creationTimeMs\":\"1463771128153\",
                      \"expirationTimeMs\":\"1463771428153\",
                      \"expirationTimeoutMs\":\"300000\"}}"
          }
      ],
      "message_id": "%s"
    })'"));

  // Add 2 GCM messages.
  std::string gcm_message_json_payload_1 =
      StringPrintf(gcm_message_json_payload_template.c_str(), "COMMAND_ID_1",
                   "COMMAND_ID_1", "0:MESSAGE%ID_1");
  gcm_connect_response.AddChunk(BuildGcmChunk(gcm_message_json_payload_1));
  std::string gcm_message_json_payload_2 =
      StringPrintf(gcm_message_json_payload_template.c_str(), "COMMAND_ID_2",
                   "COMMAND_ID_2", "0:MESSAGE%ID_2");
  gcm_connect_response.AddChunk(BuildGcmChunk(gcm_message_json_payload_2));

  // Expect to ACK both messages and patch both commands.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(
          kIotaHttpMethodPost, "https://fcm.googleapis.com/fcm/ack",
          "message_id=0%3AMESSAGE%25ID_1&token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&gcm_connect_response));
  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/COMMAND_ID_1",
                                          _)).WillOnce(Return(&patch_result));
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(
          kIotaHttpMethodPost, "https://fcm.googleapis.com/fcm/ack",
          "message_id=0%3AMESSAGE%25ID_2&token=TEST_GCM_REGISTRATION_ID"))
      .WillOnce(Return(&gcm_connect_response));
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch,
                                          "https://www.googleapis.com/weave/v1/"
                                          "commands/COMMAND_ID_2",
                                          _)).WillOnce(Return(&patch_result));
  daemon.RunUntilInactive();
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state));

  // Fail the GCM registration
  TestHttpcTransportErrorResponse gcm_registration_error;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          "https://fcm.googleapis.com/fcm/subscribe", _))
      .WillOnce(Return(&gcm_registration_error));

  daemon.RunUntilInactive();

  // Initial fetch complete.
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));

  // Advancing by one should not trigger a new poll.
  daemon.time().AdvanceTime(1);
  EXPECT_FALSE(iota_weave_cloud_should_poll_command_queue(daemon.cloud()));
  daemon.RunUntilInactive();

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  // Advancing by the polling interval should trigger another poll.
  daemon.time().AdvanceTime(kIotaWeaveCloudCommandQueuePollingIntervalSeconds);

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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl,
                          TestDaemon::FullDeviceUpdate()))
      .WillOnce(Return(&server_state));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_OFF});

  // Verify that the only the on off state is propagated.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPatch, kDefaultDeviceStateUrl,
                  TestDaemon::OnOffStateUpdate(GoogOnOff_ON_OFF_STATE_OFF)))
      .Times(1)
      .WillRepeatedly(Return(&server_state));

  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Setting the device to the same state should not trigger an update.
  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_OFF});
  EXPECT_FALSE(iota_weave_cloud_should_update_device_state(daemon.cloud()));

  // Setting it back to ON should.
  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_ON});
  EXPECT_TRUE(iota_weave_cloud_should_update_device_state(daemon.cloud()));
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&transport_error))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
  // Verify backoff because there should be no new queries until time advances.
  daemon.RunUntilInactive();

  // Initial command queue.
  TestHttpcJsonResponse empty_command_queue("{}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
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
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  // Run through the initial state updates.
  daemon.RunUntilInactive();

  // Trigger an on state update by toggling back to the default state so we can
  // re-use the default full state update string.
  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_OFF});
  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_ON});

  // Return a fatal response to the state update.
  TestHttpcFatalResponse fatal_response;
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPatch, kDefaultDeviceStateUrl,
                  TestDaemon::OnOffStateUpdate(GoogOnOff_ON_OFF_STATE_ON)))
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

}  //  namespace
}  //  namespace testing
}  //  namespace iota
