// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_WEAVE_UTIL_H_
#define LIBIOTA_TEST_WEAVE_UTIL_H_

namespace iota {
namespace testing {

static constexpr char kOAuthUrl[] =
    "https://accounts.google.com/o/oauth2/token";

static constexpr char kDefaultOAuthToken[] = R"'({
    "access_token": "beep beep",
    "expires_in": 1234,
    "token_type": "Bearer",
  })'";

static constexpr char kDefaultCommandQueue[] = R"'({
  "commands": [
    {
    "kind": "weave#command",
    "id": "TEST_DEVICE_IDfe6b7b41e-b228-ef70-3c45-51f560f62826",
    "deviceId": "TEST_DEVICE_ID",
    "creatorEmail": "fakeItUntilYouMakeIt",
    "component": "powerSwitch",
    "name": "onOff.setConfig",
    "parameters": {"state": "on"},
    "state": "queued",
    "creationTimeMs": "1461703157481",
    "expirationTimeMs": "1461703457481",
    "expirationTimeoutMs": "300000"
    }
  ]})'";

static constexpr char kDefaultCommandUrl[] =
    "https://www.googleapis.com/weave/v1/commands/"
    "TEST_DEVICE_IDfe6b7b41e-b228-ef70-3c45-51f560f62826";

static constexpr char kDefaultOAuthAccessToken[] = "beep beep";

static constexpr char kRegistrationTicket[] =
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

static constexpr char kDefaultCommandQueueUrl[] =
    "https://www.googleapis.com/weave/v1/commands/"
    "queue?deviceId=TEST_DEVICE_ID&maxResults=3";

static constexpr char kDefaultDeviceStateUrl[] =
    "https://www.googleapis.com/weave/v1/devices/TEST_DEVICE_ID";

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_WEAVE_UTIL_H_
