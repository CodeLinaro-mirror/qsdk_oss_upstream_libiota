// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "platform/common/weave.h"
#include "iota/buffer.h"
#include "test/buffer_util.h"
#include "test/test_daemon.h"

TEST(Weave, RegistrationData) {
  testing::TestDaemon daemon;

  const char kRegistrationTicket[] =
      "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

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
      R"'({"oauthClientId":"TEST_CLIENT_ID","deviceDraft":{"traits":{"switch":{}}}})'",
      testing::ToString(payload_buf));
}
