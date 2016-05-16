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
#include "test/buffer_util.h"
#include "test/json_util.h"
#include "test/string_util.h"
#include "test/test_daemon.h"
#include "test/weave_util.h"

using ::testing::InSequence;
using ::testing::Return;
using ::testing::_;

namespace iota {
namespace testing {
namespace {
static constexpr char kAccountRemovedResponse[] =
    R"'({"error":"invalid_grant"})'";

TEST(WeaveOAuthTest, InitialOAuthRequest) {
  TestDaemon daemon;
  const char kAuthCode[] = "open the pod bay doors hal";

  TestBuffer auth(kAuthCode);
  TestBuffer result;

  ASSERT_TRUE(iota_weave_build_initial_oauth_request(
      daemon.settings(), &auth.const_buf(), &result.buf()));

  std::string expected = std::string("client_id=") + TestDaemon::kClientId +  //
                         "&redirect_uri=oob" +                                //
                         "&client_secret=" + TestDaemon::kClientSecret +      //
                         "&grant_type=authorization_code" + "&code=" +
                         "open+the+pod+bay+doors+hal";
  EXPECT_EQ(expected, result.ToString());
}

TEST(WeaveOAuthTest, InitialOAuthResult) {
  std::string result = R"'({
    "access_token": "daisy daisy",
    "expires_in": 3523,
    "token_type": "Bearer",
    "refresh_token": "i can't do that dave"
  })'";

  TestBuffer result_buf(result);

  IotaConstBuffer access_token;
  IotaConstBuffer refresh_token;
  int32_t expires_in = -1;

  ASSERT_TRUE(iota_weave_get_initial_oauth_results(
      &result_buf.const_buf(), &access_token, &expires_in, &refresh_token));

  EXPECT_EQ("daisy daisy", ToString(access_token));
  EXPECT_EQ(3523, expires_in);
  EXPECT_EQ("i can't do that dave", ToString(refresh_token));
}

TEST(WeaveOAuthTest, RefreshOAuthRequest) {
  TestDaemon daemon;

  static const char kRefreshToken[] = "hyperspace sequence initiated";
  daemon.set_refresh_token(kRefreshToken);

  TestBuffer data;

  ASSERT_TRUE(
      iota_weave_build_refresh_oauth_request(daemon.settings(), &data.buf()));

  std::string expected = std::string("refresh_token=") +                  //
                         "hyperspace+sequence+initiated" +                //
                         "&client_id=" + TestDaemon::kClientId +          //
                         "&client_secret=" + TestDaemon::kClientSecret +  //
                         "&grant_type=refresh_token";
  EXPECT_EQ(expected, data.ToString());
}

TEST(WeaveOAuthTest, RefreshOAuthResult) {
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

  EXPECT_EQ("turtles all the way down", ToString(access_token));
  EXPECT_EQ(3521, expires_in);
}

TEST(WeaveOAuthTest, OAuth2Refresh) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  time_t expiration_time = daemon.time().now() - 1000;

  // If we aren't registered, ignore OAuth.
  EXPECT_FALSE(iota_weave_cloud_is_registered(daemon.cloud()));
  EXPECT_FALSE(iota_weave_cloud_is_access_expired(daemon.cloud()));

  daemon.FakeOAuthRegister(expiration_time);
  EXPECT_TRUE(iota_weave_cloud_is_registered(daemon.cloud()));
  EXPECT_TRUE(iota_weave_cloud_is_access_expired(daemon.cloud()));

  TestHttpcJsonResponse token_response(kDefaultOAuthToken);

  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response));

  // Once the oauth is refreshed, the device will fetch its command queue.
  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  // And it will update the device state.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl,
                          TestDaemon::FullDeviceUpdate()))
      .WillOnce(Return(&server_state));

  // Expect the weave cloud will refresh itself.
  daemon.RunUntilInactive();
  EXPECT_FALSE(iota_weave_cloud_is_access_expired(daemon.cloud()));

  EXPECT_EQ(std::string(kDefaultOAuthAccessToken),
            daemon.settings()->oauth2_access_token);
  EXPECT_EQ(daemon.time().now() + 1234,
            daemon.settings()->oauth2_expiration_time);
}

TEST(WeaveOAuthTest, OAuth2EarlyExpirationStateUpdate) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  // Start a daemon with a long-lived oauth token.
  daemon.FakeOAuthRegister(daemon.time().now() + 999999);

  // Verify calls happen in specified order.
  InSequence seq;

  // Initial state update with failure.
  TestHttpcAuthFailureResponse auth_failure;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&auth_failure))
      .RetiresOnSaturation();

  // OAuth refresh.
  TestHttpcJsonResponse token_response(kDefaultOAuthToken);
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response));

  // Successful state update.
  TestHttpcJsonResponse server_state(TestDaemon::FullDeviceUpdate());
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPut, kDefaultDeviceStateUrl, _))
      .WillOnce(Return(&server_state))
      .RetiresOnSaturation();

  // Initial command queue query.
  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  daemon.RunUntilInactive();
  EXPECT_EQ(std::string(kDefaultOAuthAccessToken),
            daemon.settings()->oauth2_access_token);

  // Trigger a state update, fail the initial update attempt.
  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_OFF});

  // Verify that the only the on off state is propagated.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPatch, kDefaultDeviceStateUrl,
                  TestDaemon::OnOffStateUpdate(GoogOnOff_ON_OFF_STATE_OFF)))
      .WillOnce(Return(&auth_failure))
      .RetiresOnSaturation();

  // OAuth Refresh.
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response));

  // Successful state update.
  EXPECT_CALL(
      daemon.httpc(),
      GetResponse(kIotaHttpMethodPatch, kDefaultDeviceStateUrl,
                  TestDaemon::OnOffStateUpdate(GoogOnOff_ON_OFF_STATE_OFF)))
      .WillOnce(Return(&server_state))
      .RetiresOnSaturation();

  daemon.RunUntilInactive();
}

TEST(WeaveOAuthTest, OAuth2EarlyExpirationCommandQueue) {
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

  // Failing command queue fetch.
  TestHttpcAuthFailureResponse auth_failure;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&auth_failure))
      .RetiresOnSaturation();

  // OAuth refresh.
  TestHttpcJsonResponse token_response(kDefaultOAuthToken);
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response));

  // Successful command queue query.
  TestHttpcJsonResponse empty_command_queue(R"'({})'");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodGet, kDefaultCommandQueueUrl, _))
      .WillOnce(Return(&empty_command_queue));

  daemon.RunUntilInactive();
  EXPECT_EQ(std::string(kDefaultOAuthAccessToken),
            daemon.settings()->oauth2_access_token);
}

TEST(WeaveOAuthTest, OAuth2EarlyExpirationCommandResults) {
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
  TestHttpcAuthFailureResponse auth_failure;
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, _))
      .WillOnce(Return(&auth_failure))
      .RetiresOnSaturation();

  // OAuth refresh.
  TestHttpcJsonResponse token_response(kDefaultOAuthToken);
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&token_response));

  TestHttpcJsonResponse patch_result("");
  EXPECT_CALL(daemon.httpc(),
              GetResponse(kIotaHttpMethodPatch, kDefaultCommandUrl, _))
      .WillOnce(Return(&patch_result));

  daemon.RunUntilInactive();
  EXPECT_EQ(std::string(kDefaultOAuthAccessToken),
            daemon.settings()->oauth2_access_token);
}

TEST(WeaveOAuthTest, IsAccountRemoved) {
  TestBuffer removed(kAccountRemovedResponse);
  EXPECT_TRUE(is_iota_weave_oauth_account_removed(&removed.const_buf()));

  TestBuffer other(R"'({"error":"something else"})'");
  EXPECT_FALSE(is_iota_weave_oauth_account_removed(&other.const_buf()));
}

TEST(WeaveOAuthTest, WipeOnAccountRemoved) {
  TestDaemon daemon;
  daemon.FakeGcmConnect();

  time_t expiration_time = daemon.time().now() - 1000;
  daemon.FakeOAuthRegister(expiration_time);
  EXPECT_TRUE(iota_weave_cloud_is_registered(daemon.cloud()));

  TestHttpcJsonErrorResponse account_removed(kAccountRemovedResponse);
  EXPECT_CALL(daemon.httpc(), GetResponse(kIotaHttpMethodPost, kOAuthUrl, _))
      .WillOnce(Return(&account_removed));
  daemon.RunUntilInactive();

  EXPECT_FALSE(iota_weave_cloud_is_registered(daemon.cloud()));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
