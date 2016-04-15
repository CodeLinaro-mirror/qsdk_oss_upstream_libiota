// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "iota/device.h"

TEST(DeviceTest, Constructor) {
  IotaDevice* device = iota_device_create(NULL, 0);
  iota_device_destroy(device);
}
