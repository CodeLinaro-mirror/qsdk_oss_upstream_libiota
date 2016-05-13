// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "iota/settings.h"
#include "test/buffer_util.h"
#include "test/json_util.h"

namespace iota {
namespace testing {
namespace {

TEST(SettingsTest, Parse) {
  IotaSettings settings = {};

  std::string value = R"'({
    "device_id": "wakawaka",
    "oauth2_refresh_token": "bonk",
    "oauth2_access_token": "beep",
    "oauth2_expiration_time": 123456789000,
    "gcm_registration_id": "push",
  })'";

  EXPECT_EQ(kIotaStatusSuccess,
            iota_settings_parse(&TestBuffer(value).const_buf(), &settings));

  EXPECT_STREQ("wakawaka", settings.device_id);
  EXPECT_STREQ("bonk", settings.oauth2_refresh_token);
  EXPECT_STREQ("beep", settings.oauth2_access_token);
  EXPECT_EQ(123456789000, settings.oauth2_expiration_time);
  EXPECT_STREQ("push", settings.gcm_registration_id);
}

TEST(SettingsTest, Serialize) {
  IotaSettings settings = {};

  EXPECT_FALSE(iota_settings_has_changes(&settings));

  iota_settings_set_device_id(&settings, &TestBuffer("yip").const_buf());
  EXPECT_TRUE(iota_settings_has_changes(&settings));

  iota_settings_set_oauth2_refresh_token(&settings,
                                         &TestBuffer("arf").const_buf());
  EXPECT_TRUE(iota_settings_has_changes(&settings));

  iota_settings_set_oauth2_access_token(&settings,
                                        &TestBuffer("woof").const_buf(), 12345);
  EXPECT_TRUE(iota_settings_has_changes(&settings));

  iota_settings_set_gcm_registration_id(&settings,
                                        &TestBuffer("growl").const_buf());
  EXPECT_TRUE(iota_settings_has_changes(&settings));

  std::string value = R"'({
    "device_id": "yip",
    "oauth2_refresh_token": "arf",
    "oauth2_access_token": "woof",
    "oauth2_expiration_time": 12345,
    "gcm_registration_id": "growl"
  })'";

  TestBuffer result;
  uint32_t result_version;

  EXPECT_EQ(kIotaStatusSuccess,
            iota_settings_serialize(&settings, &result_version, &result.buf()));

  EXPECT_EQ(CompactJson(value), result.ToString());

  EXPECT_EQ(4U, result_version);

  EXPECT_TRUE(iota_settings_has_changes(&settings));
  iota_settings_mark_persisted(&settings, result_version);
  EXPECT_FALSE(iota_settings_has_changes(&settings));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
