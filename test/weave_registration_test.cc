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
      StringPrintf("%s%s?key=%s", register_url_base.c_str(),
                   kRegistrationTicket, TestDaemon::kApiKey);

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPatch, register_url,
                                          TestDaemon::FullDeviceRegistration()))
      .WillOnce(Return(&register_response));

  const std::string finalize_url =
      StringPrintf("%s%s/finalize?key=%s", register_url_base.c_str(),
                   kRegistrationTicket, TestDaemon::kApiKey);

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

}  //  namespace
}  //  namespace testing
}  //  namespace iota
