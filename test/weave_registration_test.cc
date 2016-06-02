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

static constexpr char kGcmSubscribeUrl[] =
    "https://fcm.googleapis.com/fcm/subscribe";

static std::string BuildGcmConnectUrl(const char* id) {
  return StringPrintf("https://fcm.googleapis.com/fcm/bind?token=%s", id);
}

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

TEST(WeaveTest, RegistrationFlow) {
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
                          "https://www.googleapis.com/weave/v1/commands/"
                          "queue?deviceId=elrobot&maxResults=2",
                          _))
      .WillOnce(Return(&empty_command_queue));

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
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

TEST(WeaveTest, RegisterInProgress) {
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

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaWeaveCloudStateRegistrationStarted,
            iota_weave_cloud_get_state(daemon.cloud()));

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaStatusRegistrationInProgress,
            callback_data.registration_status);
}

TEST(WeaveTest, AlreadyRegistered) {
  TestDaemon daemon;
  daemon.FakeOAuthRegister(daemon.time().now() + 100);

  EXPECT_EQ(kIotaWeaveCloudStateRegistrationComplete,
            iota_weave_cloud_get_state(daemon.cloud()));

  RegistrationCallbackData callback_data;

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaStatusRegistrationExists, callback_data.registration_status);
}

TEST(WeaveTest, RegistrationFlow_RegistrationFailureFatal) {
  TestDaemon daemon;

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

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedInitResponse,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveTest, RegistrationFlow_FinalizeFailureFatal) {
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

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedFinalize,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveTest, RegistrationFlow_OAuthFailureFatal) {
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

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_EQ(kIotaStatusRegistrationFailedOAuth,
            callback_data.registration_status);
  EXPECT_EQ(kIotaWeaveCloudStateRegistrationFailed,
            iota_weave_cloud_get_state(daemon.cloud()));
}

TEST(WeaveTest, LargeDeviceStateRegistrationFailure) {
  TestDaemon daemon;

  // Maximally fill in the device state such that it overflows the scratch
  // buffer, and ensure that the registration fails out early.
  daemon.SetMaximalGoogDeviceState();

  RegistrationCallbackData callback_data;

  host_iota_daemon_register(daemon.daemon(), kRegistrationTicket,
                            &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  daemon.RunUntilInactive();

  EXPECT_NE(kIotaStatusSuccess, callback_data.registration_status);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
