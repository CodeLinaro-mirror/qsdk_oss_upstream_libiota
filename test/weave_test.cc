// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "platform/common/weave.h"
#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "test/buffer_util.h"
#include "test/test_daemon.h"

static const char kRegistrationTicket[] =
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

TEST(Weave, RegistrationData) {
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

TEST(Weave, FinalizeRegistrationURL) {
  testing::TestDaemon daemon;

  uint8_t finalize_url_bytes[256];
  IotaBuffer finalize_url_buf =
      iota_buffer(finalize_url_bytes, 0, sizeof(finalize_url_bytes));
  ASSERT_TRUE(iota_weave_build_finalize_registration(
      daemon.settings(), daemon.device(), kRegistrationTicket,
      &finalize_url_buf, NULL));

  EXPECT_EQ(std::string("/clouddevices/v1/registrationTickets/") +
                kRegistrationTicket + "/finalize?key=" + daemon.kApiKey,
            testing::ToString(finalize_url_buf));
}

TEST(Weave, AuthorizationToken) {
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

TEST(Weave, InvalidAuthorizationToken) {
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
  ASSERT_TRUE(iota_weave_get_finalize_results(&result_buffer, &auth_code));
}
