// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_TEST_DAEMON_H_
#define LIBIOTA_TEST_TEST_DAEMON_H_

#include "iota/device.h"
#include "iota/trait/onoff.h"
#include "platform/host/daemon.h"

namespace testing {

class TestDaemon {
 public:
  static constexpr char kApiKey[] = "TEST_API_KEY";
  static constexpr char kClientId[] = "TEST_CLIENT_ID";

  TestDaemon();
  ~TestDaemon();

  IotaDaemon* daemon();

  IotaDevice* device();

  IotaSettings* settings();

 private:
  IotaOnOffTrait* onoff_;

  IotaDaemon* daemon_;
};

}  // namespace testing

#endif  // LIBIOTA_TEST_TEST_DAEMON_H_
