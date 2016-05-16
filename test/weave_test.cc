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

IotaTraitCommandContext ParseCommandContextOrDie(
    const IotaConstBuffer* command_json) {
  IotaTraitCommandContext command_context = {};
  IotaStatus parse_status =
      iota_trait_command_context_parse_json(&command_context, command_json);
  assert(iota_status_is_success(parse_status));
  return command_context;
}

TEST(WeaveTest, RegistrationData) {
  TestDaemon daemon;

  TestBuffer url;
  TestBuffer payload(4096);

  ASSERT_TRUE(iota_weave_build_registration_ticket(
      daemon.settings(), daemon.device(), kRegistrationTicket, &url.buf(),
      &payload.buf()));

  EXPECT_EQ(
      std::string("https://www.googleapis.com/weave/v1/registrationTickets/") +
          kRegistrationTicket + "?key=" + daemon.kApiKey,
      url.ToString());

  std::string expected = R"'({
    "oauthClientId": "TEST_CLIENT_ID",
    "deviceDraft": {
      "traits": {
        "onOff": {
          "commands": {
            "setConfig": {
              "parameters": {
                "state": {
                  "type": "string",
                  "enum": ["on",
                  "off"]
                }
              }
            }
          },
          "state": {
            "state": {
              "type": "string",
              "enum": ["on",
              "off"],
              "isRequired": true
            }
          }
        },
        "brightness": {
          "commands": {
            "setConfig": {
              "parameters": {
                "brightness": {
                  "type": "number",
                  "maximum": 1.0,
                  "minimum": 0.0
                }
              }
            }
          },
          "state": {
            "brightness": {
              "type": "number",
              "maximum": 1.0,
              "minimum": 0.0,
              "isRequired": true
            }
          }
        }
      },
      "components": {
        "switch": {
          "traits": ["onOff"],
          "state": {
            "onOff": {
              "state": "on"
            }
          }
        },
        "dimmer": {
          "traits": ["brightness"],
          "state": {
            "brightness": {
              "brightness": 0.000000
            }
          }
        }
      },
      "modelManifestId": "AIAAA",
      "uiDeviceKind": "light",
      "channel": {
        "supportedType": "pull"
      }
    }
  })'";
  EXPECT_EQ(CompactJson(expected), CompactJson(payload.ToString()));
}

TEST(WeaveTest, FinalizeRegistrationURL) {
  TestDaemon daemon;

  TestBuffer finalize_url;
  TestBuffer registration_ticket(kRegistrationTicket);

  ASSERT_TRUE(iota_weave_build_finalize_registration(
      daemon.settings(), daemon.device(), &registration_ticket.const_buf(),
      &finalize_url.buf()));

  EXPECT_EQ(
      std::string("https://www.googleapis.com/weave/v1/registrationTickets/") +
          kRegistrationTicket + "/finalize?key=" + daemon.kApiKey,
      finalize_url.ToString());
}

TEST(WeaveTest, AuthorizationToken) {
  std::string finalize_result = R"'({
    "kind": "weave#registrationTicket",
    "deviceId": "plotticus",
    "deviceDraft": {"deviceKind": "vendor", "foo": [1,2,3]},
    "robotAccountEmail": "robot@robotemail.com",
    "robotAccountAuthorizationCode": "open the pod bay doors hal"
  })'";

  TestBuffer result_buffer(finalize_result);

  IotaConstBuffer auth_code;
  IotaConstBuffer device_id;
  ASSERT_TRUE(iota_weave_get_finalize_results(&result_buffer.const_buf(),
                                              &auth_code, &device_id));

  EXPECT_EQ("open the pod bay doors hal", ToString(auth_code));
  EXPECT_EQ("plotticus", ToString(device_id));
}

TEST(WeaveTest, InvalidAuthorizationToken) {
  // Doubly nested.
  std::string nested_finalize_result = R"'({{
    "kind": "weave#registrationTicket",
    "deviceDraft": {"deviceKind": "vendor", "foo": [1,2,3]},
    "robotAccountEmail": "robot@robotemail.com",
    "robotAccountAuthorizationCode": "open the pod bay doors hal"
  }})'";

  TestBuffer result_buffer(nested_finalize_result);

  IotaConstBuffer auth_code;
  IotaConstBuffer device_id;
  ASSERT_FALSE(iota_weave_get_finalize_results(&result_buffer.const_buf(),
                                               &auth_code, &device_id));
}

struct RegistrationCallbackData {
  IotaStatus registration_status = kIotaStatusUnknown;
};

static void registration_callback_(IotaWeaveCloud* cloud,
                                   IotaStatus status,
                                   void* data) {
  RegistrationCallbackData* callback_data =
      reinterpret_cast<RegistrationCallbackData*>(data);
  callback_data->registration_status = status;
}

TEST(WeaveTest, RegistrationFlow) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  const std::string register_url_base =
      std::string("https://www.googleapis.com/weave/v1/registrationTickets/");

  TestHttpcJsonResponse register_response(std::string("{\"id\":\"") +
                                          kRegistrationTicket + "\"}");

  const std::string register_url =
      register_url_base + kRegistrationTicket + "?key=" + TestDaemon::kApiKey;

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, register_url, _))
      .WillOnce(Return(&register_response));

  const std::string finalize_url = register_url_base + kRegistrationTicket +
                                   "/finalize?key=" + TestDaemon::kApiKey;

  TestHttpcJsonResponse finalize_response(
      R"'({
      "kind": "weave#registrationTicket",
      "deviceId": "elrobot",
      "deviceDraft": {"deviceKind": "vendor", "foo": [1,2,3]},
      "robotAccountEmail": "robot@robotemail.com",
      "robotAccountAuthorizationCode": "open the pod bay doors hal"
    })'");

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, finalize_url, _))
      .WillOnce(Return(&finalize_response));

  TestHttpcJsonResponse token_response(
      R"'({
      "access_token": "daisy daisy",
      "expires_in": 3523,
      "token_type": "Bearer",
      "refresh_token": "i can't do that dave"
    })'");

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response));

  // Once the device is OAuth registered, it will register with GCM.
  TestHttpcJsonResponse gcm_registration_id_response(
      R"'({
      "token": "my_push_token"
    })'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPost,
                  "https://fcm.googleapis.com/staging/fcm/connect/subscribe",
                  _))
      .WillOnce(Return(&gcm_registration_id_response));

  // Once the device is GCM registered, it will connect to GCM.
  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  gcm_connect_response.AddChunk("10\n[[5,[{}]]]");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet,
                          "https://fcm.googleapis.com/staging/fcm/connect/"
                          "bind?token=my_push_token",
                          _))
      .WillOnce(Return(&gcm_connect_response));

  // Once the device is GCM registered, it will fetch its command queue.
  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(
          kIotaHttpMethodGet,
          "https://www.googleapis.com/weave/v1/commands/queue?deviceId=elrobot",
          _))
      .WillOnce(Return(&empty_command_queue));

  iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                       &registration_callback_,
                       reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusSuccess, callback_data.registration_status);

  EXPECT_EQ(kIotaWeaveCloudStateRegistrationComplete,
            iota_weave_cloud_get_state(daemon.cloud()));

  EXPECT_EQ(std::string("elrobot"), daemon.settings()->device_id);
  EXPECT_EQ(std::string("daisy daisy"), daemon.settings()->oauth2_access_token);
  EXPECT_EQ(daemon.time().now() + 3523,
            daemon.settings()->oauth2_expiration_time);
  EXPECT_EQ(std::string("i can't do that dave"),
            daemon.settings()->oauth2_refresh_token);
  EXPECT_EQ(std::string("my_push_token"),
            daemon.settings()->gcm_registration_id);

  EXPECT_NE("", daemon.storage().Get(kIotaStorageFileNameSettings));

  // Verify registration status is preserved.
  daemon.Reset();
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationComplete,
            iota_weave_cloud_get_state(daemon.cloud()));

  // Wiping storage and restarting should wipe registration.
  daemon.storage().Clear();
  daemon.Reset();
  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveTest, GcmConnectionDraining) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // Connect to GCM with the GCM registration ID from settings.
  std::string gcm_connect_url = StringPrintf(
      "https://fcm.googleapis.com/staging/fcm/connect/bind?token=%s",
      TestDaemon::kTestGcmRegistrationId);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk("10\n[[0,[{}]]]");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, gcm_connect_url, _))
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
  gcm_connect_response.AddChunk("10\n[[1,[{}]]]");
  daemon.RunUntilInactive();

  // Add a CONNECTION_DRAINING message from GCM.
  gcm_connect_response.AddChunk(
      "71\n[[6,[{\"message_type\":\"control\",\"control_type\":\"CONNECTION_"
      "DRAINING\"}]]]");

  // The device will reconnect to GCM when it gets the CONNECTION_DRAINING
  // message.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, gcm_connect_url, _))
      .WillOnce(Return(&gcm_connect_response));
  daemon.RunUntilInactive();
}

TEST(WeaveTest, GcmWeaveNotificationToAck) {
  TestDaemon daemon;
  daemon.FakeGcmRegister();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // Connect to GCM with the GCM registration ID from settings.
  std::string gcm_connect_url = StringPrintf(
      "https://fcm.googleapis.com/staging/fcm/connect/bind?token=%s",
      TestDaemon::kTestGcmRegistrationId);

  TestHttpcStreamingTextHtmlResponse gcm_connect_response;

  // GCM has an initial response ready for the device.
  gcm_connect_response.AddChunk("10\n[[0,[{}]]]");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, gcm_connect_url.c_str(), _))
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
              "key": "11",
              "value": "22"
          }
      ],
      "from": "119990177333",
      "message_id": "0:1462829773509639%00000d49f9fd7ecd",
      "sent": 1462829773506,
      "time_to_live": 299
    })'");
  // The chunk format is the length, a newline, then the JSON payload.
  gcm_connect_response.AddChunk(std::string("201\n") +
                                gcm_message_json_payload);

  // The device will ack the GCM message.
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          "https://fcm.googleapis.com/staging/fcm/connect/ack",
                          // TODO(mcolagrosso): Add post body to the check.
                          _))
      .WillOnce(Return(&gcm_connect_response));
  daemon.RunUntilInactive();
}

TEST(WeaveTest, CommandQueuePolling) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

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

TEST(WeaveTest, CommandQueueDispatch) {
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

TEST(WeaveTest, CommandQueueDispatchFail) {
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
      "state" : "error",
      "error" : {
        "code" : "unknown"
      }
    })'");

  // Mock a callback failure
  EXPECT_CALL(daemon.on_off_handler(), SetConfig(_, _, _, _))
      .WillOnce(Return(kIotaTraitCallbackStatusFailure));

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, expected))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
}

typedef struct {
  uint32_t callback_count;
  std::string full_request_data;
} ResponseInfo;

static size_t handle_stream_request(IotaHttpClientResponse* response,
                                    IotaHttpClientError* error,
                                    void* user_data) {
  ResponseInfo* response_info = (ResponseInfo*)user_data;
  response_info->callback_count++;
  std::string* full_request_data = &response_info->full_request_data;
  full_request_data->append((const char*)response->data);
  return iota_buffer_get_length(&response->data_buf);
}

TEST(WeaveTest, StreamingResponse) {
  TestDaemon daemon;
  const char* url = "https://localhost:9877";
  const std::string chunk1("10\n[[0,[{}]]]");
  const std::string chunk2("10\n[[1,[{}]]]");
  const std::string chunk3("10\n[[2,[{}]]]");
  const std::string chunk4("10\n[[3,[{}]]]");

  IotaHttpClientRequest* req =
      daemon.httpc().CreateRequest(kIotaHttpMethodGet, url, "" /* data */);
  daemon.httpc().provider()->set_stream_response_callback(
      daemon.httpc().provider(), req, &handle_stream_request);

  TestHttpcStreamingTextHtmlResponse streaming_response;

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodGet, url, _))
      .WillOnce(Return(&streaming_response));

  ResponseInfo response_info;
  response_info.callback_count = 0;
  response_info.full_request_data = "";
  daemon.httpc().provider()->send_request(daemon.httpc().provider(), req,
                                          nullptr /* response callback */,
                                          &response_info);

  streaming_response.AddChunk(chunk1);
  daemon.RunUntilInactive();

  streaming_response.AddChunk(chunk2);
  daemon.RunUntilInactive();

  streaming_response.AddChunk(chunk3);
  daemon.RunUntilInactive();

  streaming_response.AddChunk(chunk4);
  daemon.RunUntilInactive();

  EXPECT_EQ(4u, response_info.callback_count);
  EXPECT_EQ(chunk1 + chunk2 + chunk3 + chunk4, response_info.full_request_data);
}

TEST(WeaveTest, DispatchPresent) {
  TestDaemon daemon;

  TestBuffer command_json(R"'({
    "component": "switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "on"},
    "id": "McOven"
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

TEST(WeaveTest, DispatchNoHandler) {
  TestDaemon daemon;
  daemon.ClearOnOffCallbacks();

  TestBuffer command_json(R"'({
    "component": "switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "on"},
    "id": "McOven"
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

TEST(WeaveTest, DispatchInvalidParameters) {
  TestDaemon daemon;
  TestBuffer command_json(R"'({
    "component": "switch",
    "name": "onOff.setConfig",
    "parameters": {"state": "helicopter"},
    "id": "McOven"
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

TEST(WeaveTest, DispatchComponentNotPresent) {
  TestDaemon daemon;

  TestBuffer command_json(R"'({
    "component": "not_a_present_component",
    "name": "trait.name",
    "parameters": {"state": "on"},
    "id": "McOven"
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
    "component": "switch",
    "parameters": {"state": "on"},
    "id": "McOven"
    })'");

  IotaTraitCommandContext command_context = {};

  EXPECT_NE(kIotaStatusSuccess,
            iota_trait_command_context_parse_json(&command_context,
                                                  &command_json.const_buf()));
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
