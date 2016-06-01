// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "iota/device.h"
#include "test/test_daemon.h"

namespace iota {
namespace testing {
namespace {

TEST(DeviceTest, Constructor) {
  IotaDevice* device = iota_device_create(NULL, 0, kIotaDeviceKindLight,
                                          (IotaModelManifestId){"AIAAA"});
  iota_device_destroy(device);
}

TEST(DeviceTest, StateVersion) {
  TestDaemon daemon;

  IotaStateVersion version = iota_device_get_state_version(daemon.device());

  GoogOnOff_set_state(daemon.on_off(),
                      (GoogOnOff_State){GoogOnOff_ON_OFF_STATE_OFF});

  // Verify that the version number changes with the state change.
  EXPECT_NE(version, iota_device_get_state_version(daemon.device()));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
