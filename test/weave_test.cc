// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "platform/common/weave.h"
#include "platform/common/weave_dispatch.h"
#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "test/buffer_util.h"
#include "test/test_daemon.h"

static const char kRegistrationTicket[] =
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

TEST(WeaveTest, RegistrationData) {
  testing::TestDaemon daemon;

  uint8_t url_bytes[256];
  IotaBuffer url_buf = iota_buffer(url_bytes, 0, sizeof(url_bytes));

  uint8_t payload_bytes[4096];
  IotaBuffer payload_buf = iota_buffer(payload_bytes, 0, sizeof(payload_bytes));

  ASSERT_TRUE(iota_weave_build_registration_ticket(
      daemon.settings(), daemon.device(), kRegistrationTicket, &url_buf,
      &payload_buf));

  EXPECT_EQ(std::string("/clouddevices/v1/registrationTickets/") +
                kRegistrationTicket + "?key=" + daemon.kApiKey,
            testing::ToString(url_buf));

  EXPECT_EQ(
      R"'({"oauthClientId":"TEST_CLIENT_ID",)'"
      R"'("deviceDraft":{"traits":{"switch":{}}}})'",
      testing::ToString(payload_buf));
}

TEST(WeaveTest, FinalizeRegistrationURL) {
  testing::TestDaemon daemon;

  uint8_t finalize_url_bytes[256];
  IotaBuffer finalize_url_buf =
      iota_buffer(finalize_url_bytes, 0, sizeof(finalize_url_bytes));

  IotaConstBuffer registration_ticket = iota_const_buffer(
      (const uint8_t*)kRegistrationTicket, strlen(kRegistrationTicket));

  ASSERT_TRUE(iota_weave_build_finalize_registration(
      daemon.settings(), daemon.device(), &registration_ticket,
      &finalize_url_buf, NULL));

  EXPECT_EQ(std::string("/clouddevices/v1/registrationTickets/") +
                kRegistrationTicket + "/finalize?key=" + daemon.kApiKey,
            testing::ToString(finalize_url_buf));
}

TEST(WeaveTest, AuthorizationToken) {
  std::string finalize_result = R"'({
    "kind": "clouddevices#registrationTicket",
    "deviceDraft": {"deviceKind": "vendor", "foo": [1,2,3]},
    "robotAccountEmail": "robot@robotemail.com",
    "robotAccountAuthorizationCode": "open the pod bay doors hal"
  })'";

  IotaConstBuffer result_buffer = iota_const_buffer(
      reinterpret_cast<const uint8_t*>(finalize_result.c_str()),
      finalize_result.length());

  IotaConstBuffer auth_code;
  ASSERT_TRUE(iota_weave_get_finalize_results(&result_buffer, &auth_code));

  EXPECT_EQ("open the pod bay doors hal", testing::ToString(auth_code));
}

TEST(WeaveTest, InvalidAuthorizationToken) {
  // Doubly nested.
  std::string nested_finalize_result = R"'({{
    "kind": "clouddevices#registrationTicket",
    "deviceDraft": {"deviceKind": "vendor", "foo": [1,2,3]},
    "robotAccountEmail": "robot@robotemail.com",
    "robotAccountAuthorizationCode": "open the pod bay doors hal"
  }})'";

  IotaConstBuffer result_buffer = iota_const_buffer(
      reinterpret_cast<const uint8_t*>(nested_finalize_result.c_str()),
      nested_finalize_result.length());

  IotaConstBuffer auth_code;
  ASSERT_FALSE(iota_weave_get_finalize_results(&result_buffer, &auth_code));
}

TEST(WeaveTest, InitialOAuthRequest) {
  testing::TestDaemon daemon;
  const char kAuthCode[] = "open the pod bay doors hal";
  IotaConstBuffer auth_buf =
      iota_const_buffer((const uint8_t*)kAuthCode, strlen(kAuthCode));

  uint8_t data_bytes[512];
  IotaBuffer data_buf = iota_buffer(data_bytes, 0, sizeof(data_bytes));

  ASSERT_TRUE(iota_weave_build_initial_oauth_request(daemon.settings(),
                                                     &auth_buf, &data_buf));

  std::string expected =
      std::string("client_id=") + testing::TestDaemon::kClientId +  //
      "&redirect_uri=oob" +                                         //
      "&client_secret=" + testing::TestDaemon::kClientSecret +      //
      "&grant_type=authorization_code" + "&code=" + kAuthCode;
  EXPECT_EQ(expected, testing::ToString(data_buf));
}

TEST(WeaveTest, InitialOAuthResult) {
  std::string result = R"'({
    "access_token": "daisy daisy",
    "expires_in": 3523,
    "token_type": "Bearer",
    "refresh_token": "i can't do that dave"
  })'";

  IotaConstBuffer result_buffer = iota_const_buffer(
      reinterpret_cast<const uint8_t*>(result.c_str()), result.length());

  IotaConstBuffer access_token;
  IotaConstBuffer refresh_token;
  int32_t expires_in = -1;

  ASSERT_TRUE(iota_weave_get_initial_oauth_results(
      &result_buffer, &access_token, &expires_in, &refresh_token));

  EXPECT_EQ("daisy daisy", testing::ToString(access_token));
  EXPECT_EQ(3523, expires_in);
  EXPECT_EQ("i can't do that dave", testing::ToString(refresh_token));
}

TEST(WeaveTest, RefreshOAuthRequest) {
  testing::TestDaemon daemon;

  static const char kRefreshToken[] = "hyperspace sequence initiated";
  daemon.set_refresh_token(kRefreshToken);

  uint8_t data_bytes[512];
  IotaBuffer data_buf = iota_buffer(data_bytes, 0, sizeof(data_bytes));

  ASSERT_TRUE(
      iota_weave_build_refresh_oauth_request(daemon.settings(), &data_buf));

  std::string expected = std::string("refresh_token=") + kRefreshToken +   //
                         "&client_id=" + testing::TestDaemon::kClientId +  //
                         "&client_secret=" +
                         testing::TestDaemon::kClientSecret +  //
                         "&grant_type=refresh_token";
  EXPECT_EQ(expected, testing::ToString(data_buf));
}

TEST(WeaveTest, RefreshOAuthResult) {
  std::string result = R"'({
    "access_token": "turtles all the way down",
    "expires_in": 3521,
  })'";

  IotaConstBuffer result_buffer = iota_const_buffer(
      reinterpret_cast<const uint8_t*>(result.c_str()), result.length());

  IotaConstBuffer access_token;
  int32_t expires_in = -1;

  ASSERT_TRUE(iota_weave_get_refresh_oauth_results(&result_buffer,
                                                   &access_token, &expires_in));

  EXPECT_EQ("turtles all the way down", testing::ToString(access_token));
  EXPECT_EQ(3521, expires_in);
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
  testing::TestDaemon daemon;

  IotaWeaveCloud* cloud = daemon.cloud();

  EXPECT_EQ(kIotaWeaveCloudStateUnknown, iota_weave_cloud_get_state(cloud));

  RegistrationCallbackData callback_data;

  iota_weave_cloud_register(cloud, kRegistrationTicket, &registration_callback_,
                            reinterpret_cast<void*>(&callback_data));

  EXPECT_EQ(kIotaStatusSuccess, callback_data.registration_status);

  EXPECT_EQ(kIotaWeaveCloudStateRegistrationComplete,
            iota_weave_cloud_get_state(cloud));
}

TEST(WeaveTest, DispatchPresent) {
  testing::TestDaemon daemon;
  std::string command = R"'({
    "component": "switch",
    "name": "onOff.setConfig"
    })'";

  IotaConstBuffer command_buf = iota_const_buffer_from_str(command.c_str());

  uint8_t result_bytes[512];
  IotaBuffer result_buf = iota_buffer(result_bytes, 0, sizeof(result_bytes));
  EXPECT_EQ(kIotaStatusSuccess,
            iota_weave_dispatch(daemon.device(), &command_buf, &result_buf));
}

TEST(WeaveTest, DispatchComponentNotPresent) {
  testing::TestDaemon daemon;
  std::string command = R"'({
    "component": "not_a_present_component",
    "name": "trait.name"
    })'";

  IotaConstBuffer command_buf = iota_const_buffer_from_str(command.c_str());

  uint8_t result_bytes[512];
  IotaBuffer result_buf = iota_buffer(result_bytes, 0, sizeof(result_bytes));
  EXPECT_EQ(kIotaStatusCommandComponentNotFound,
            iota_weave_dispatch(daemon.device(), &command_buf, &result_buf));
}

TEST(WeaveTest, DispatchCommandNameMissing) {
  testing::TestDaemon daemon;
  std::string command = R"'({
    "component": "switch",
    })'";

  IotaConstBuffer command_buf = iota_const_buffer_from_str(command.c_str());

  uint8_t result_bytes[512];
  IotaBuffer result_buf = iota_buffer(result_bytes, 0, sizeof(result_bytes));
  EXPECT_EQ(kIotaStatusCommandParseFailure,
            iota_weave_dispatch(daemon.device(), &command_buf, &result_buf));
}
