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
#include "test/test_daemon.h"
#include "test/weave_util.h"

using ::testing::InSequence;
using ::testing::Return;
using ::testing::StartsWith;
using ::testing::_;

namespace iota {
namespace testing {
namespace {

static constexpr char kFinalizeResponse[] =
    R"'({
    "kind": "weave#registrationTicket",
    "deviceId": "elrobot",
    "deviceDraft": {"deviceKind": "vendor", "foo": [1,2,3]},
    "robotAccountEmail": "robot@robotemail.comododragonsarentreallyatld",
    "robotAccountAuthorizationCode": "open the pod bay doors hal"
  })'";

static constexpr char kOAuthToken[] =
    R"'({
    "access_token": "daisy daisy",
    "expires_in": 3523,
    "token_type": "Bearer",
    "refresh_token": "i can't do that dave"
  })'";

static constexpr char kGcmToken[] =
    R"'({
    "token": "my_push_token"
  })'";

static constexpr char kRegisterUrlBase[] =
    "https://www.googleapis.com/weave/v1/registrationTickets/";

static std::string BuildRegistrationUrl(const std::string& ticket,
                                        const std::string& api_key) {
  return StringPrintf("%s%s?key=%s", kRegisterUrlBase, ticket.c_str(),
                      api_key.c_str());
}

static std::string BuildRegistrationFinalizeUrl(const std::string& ticket,
                                                const std::string& api_key) {
  return StringPrintf("%s%s/finalize?key=%s", kRegisterUrlBase, ticket.c_str(),
                      api_key.c_str());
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

TEST(WeaveRegistrationTest, RegistrationFlow) {
  WeaveEventCallbackVector weave_event_callbacks;

  TestDaemon daemon;
  iota_weave_cloud_set_event_callback(daemon.cloud(), weave_callback_,
                                      &weave_event_callbacks);

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcJsonResponse register_response(std::string("{\"id\":\"") +
                                          kRegistrationTicket + "\"}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&register_response));

  TestHttpcJsonResponse finalize_response(kFinalizeResponse);
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          BuildRegistrationFinalizeUrl(kRegistrationTicket,
                                                       TestDaemon::kApiKey),
                          _))
      .WillOnce(Return(&finalize_response));

  std::string expected_oauth_data =
      std::string("client_id=") + TestDaemon::kClientId +  //
      "&redirect_uri=oob" +                                //
      "&client_secret=" + TestDaemon::kClientSecret +      //
      "&grant_type=authorization_code" + "&code=" +
      "open+the+pod+bay+doors+hal";

  TestHttpcJsonResponse oauth_token_response(kOAuthToken);
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kOAuthUrl, expected_oauth_data))
      .WillOnce(Return(&oauth_token_response));

  // Once the device is OAuth registered, it will register with GCM.
  TestHttpcJsonResponse gcm_registration_id_response(kGcmToken);
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost, kGcmSubscribeUrl, _))
      .WillOnce(Return(&gcm_registration_id_response));

  // Once is registered with GCM, it will update the Weave server with
  // its new device channel.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPatch,
                  "https://www.googleapis.com/weave/v1/devices/elrobot",
                  TestDaemon::DeviceChannelUpdate(
                      kIotaWeaveCloudDeviceChannelTypeGcm, "my_push_token")))
      .WillOnce(Return(&finalize_response));

  // Once the device is GCM registered, it will also connect to GCM.
  TestHttpcStreamingTextHtmlResponse gcm_connect_response;
  gcm_connect_response.AddChunk("10\n[[0,[{}]]]");
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodGet, BuildGcmConnectUrl("my_push_token"), _))
      .WillOnce(Return(&gcm_connect_response));

  // Once the device is GCM registered, it will fetch its command queue.
  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet,
                          ::testing::StartsWith(
                              "https://www.googleapis.com/weave/v1/commands/"
                              "queue?deviceId=elrobot&maxResults="),
                          _))
      .WillOnce(Return(&empty_command_queue));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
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
  iota_weave_cloud_set_event_callback(daemon.cloud(), weave_callback_,
                                      &weave_event_callbacks);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationComplete,
            iota_weave_cloud_get_state(daemon.cloud()));
  EXPECT_NE(kIotaGcmUnknown, daemon.cloud()->gcm_fsm.state);

  // Verify that the wipeout function wipes registration.
  iota_weave_cloud_wipeout(daemon.cloud());
  ASSERT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));
  ASSERT_EQ(kIotaWeaveCloudOAuthStateUnknown, daemon.cloud()->oauth_state);
  ASSERT_EQ(kIotaGcmUnknown, daemon.cloud()->gcm_fsm.state);

  // Verify that the correct number of event_callbacks were sent
  ASSERT_EQ(weave_event_callbacks.size(), (size_t)3);

  // Verify that the correct callbacks were sent
  EXPECT_EQ(weave_event_callbacks[0].first,
            kIotaWeaveCloudRegistrationSucceededEvent);
  EXPECT_EQ(weave_event_callbacks[1].first,
            kIotaWeaveCloudOnlineStatusChangedEvent);
  IotaWeaveEventData event_data = weave_event_callbacks[1].second;
  EXPECT_TRUE(event_data.online_status_changed.online);
  EXPECT_EQ(weave_event_callbacks[2].first,
            kIotaWeaveCloudWipeoutCompletedEvent);
}

TEST(WeaveRegistrationTest, RegisterInProgress) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  // Response defined so that the fixture finds something, but the result is not
  // processed because RunUntilInactive is never called.
  TestHttpcFatalResponse ignored_response;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&ignored_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaWeaveCloudStateRegistrationStarted,
            iota_weave_cloud_get_state(daemon.cloud()));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaStatusRegistrationInProgress,
            callback_data.registration_status);
}

TEST(WeaveRegistrationTest, AlreadyRegistered) {
  TestDaemon daemon;
  daemon.FakeOAuthRegister(daemon.time().now() + 100);

  EXPECT_EQ(kIotaWeaveCloudStateRegistrationComplete,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaStatusRegistrationExists, callback_data.registration_status);
}

TEST(WeaveRegistrationTest, RegistrationFlow_RegistrationFailureFatal) {
  WeaveEventCallbackVector weave_event_callbacks;

  TestDaemon daemon;
  iota_weave_cloud_set_event_callback(daemon.cloud(), weave_callback_,
                                      &weave_event_callbacks);

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcFatalResponse fatal_response;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&fatal_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedInitResponse,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));

  // Verify that only one callback was sent.
  ASSERT_EQ(weave_event_callbacks.size(), (size_t)1);

  // Verify that the registration failed callback was sent.
  ASSERT_EQ(weave_event_callbacks[0].first,
            kIotaWeaveCloudRegistrationFailedEvent);
}

TEST(WeaveRegistrationTest, RegistrationFlow_RegistrationRequestErrorResponse) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&error_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedInitResponse,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveRegistrationTest, RegistrationFlow_FinalizeFailureFatal) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcJsonResponse register_response(std::string("{\"id\":\"") +
                                          kRegistrationTicket + "\"}");

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&register_response));

  TestHttpcFatalResponse fatal_response;

  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          BuildRegistrationFinalizeUrl(kRegistrationTicket,
                                                       TestDaemon::kApiKey),
                          _))
      .WillOnce(Return(&fatal_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedFinalize,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveRegistrationTest, RegistrationFlow_FinalizeRequestErrorResponse) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcJsonResponse register_response(std::string("{\"id\":\"") +
                                          kRegistrationTicket + "\"}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&register_response));

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          BuildRegistrationFinalizeUrl(kRegistrationTicket,
                                                       TestDaemon::kApiKey),
                          _))
      .WillOnce(Return(&error_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedFinalize,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveRegistrationTest, RegistrationFlow_OAuthFailureFatal) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcJsonResponse register_response(std::string("{\"id\":\"") +
                                          kRegistrationTicket + "\"}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&register_response));

  TestHttpcJsonResponse finalize_response(kFinalizeResponse);
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          BuildRegistrationFinalizeUrl(kRegistrationTicket,
                                                       TestDaemon::kApiKey),
                          _))
      .WillOnce(Return(&finalize_response));

  TestHttpcFatalResponse fatal_response;
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&fatal_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedOAuth,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveRegistrationTest, RegistrationFlow_OAuthRequestErrorResponse) {
  TestDaemon daemon;

  EXPECT_EQ(kIotaWeaveCloudStateUnknown,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  TestHttpcJsonResponse register_response(std::string("{\"id\":\"") +
                                          kRegistrationTicket + "\"}");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch,
                          BuildRegistrationUrl(kRegistrationTicket,
                                               TestDaemon::kApiKey),
                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&register_response));

  TestHttpcJsonResponse finalize_response(kFinalizeResponse);
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPost,
                          BuildRegistrationFinalizeUrl(kRegistrationTicket,
                                                       TestDaemon::kApiKey),
                          _))
      .WillOnce(Return(&finalize_response));

  TestHttpcRequestErrorResponse error_response;
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&error_response));

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedOAuth,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveRegistrationTest, LargeDeviceStateRegistrationFailure) {
  TestDaemon daemon;
  daemon.SetWeaveScratchBufferCapacity(1024);

  // Maximally fill in the device state such that it overflows the scratch
  // buffer, and ensure that the registration fails out early.
  daemon.SetMaximalGoogDeviceState();

  RegistrationCallbackData callback_data;

  iota_weave_cloud_register(daemon.cloud(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_NE(kIotaStatusSuccess, callback_data.registration_status);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
