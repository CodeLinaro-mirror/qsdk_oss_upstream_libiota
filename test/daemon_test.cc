// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "platform/host/daemon.h"
#include "test/test_daemon.h"
#include "test/test_httpc.h"
#include "test/test_storage.h"
#include "test/test_time.h"

namespace iota {
namespace testing {
namespace {

TEST(DaemonTest, Constructor) {
  iota::testing::TestHttpcProvider httpc;
  iota::testing::TestTimeProvider time;
  iota::testing::TestStorageProvider storage;

  IotaProviders providers = {};
  providers.time = time.provider();
  providers.httpc = httpc.provider();
  providers.storage = storage.provider();

  IotaOauth2Keys oauth2_keys = {};

  IotaDaemon* daemon = host_iota_daemon_create_with_providers(
      NULL, 0, kIotaDeviceKindLight, (IotaModelManifestId){"AIAAA"},
      &oauth2_keys, providers);

  iota_daemon_destroy(daemon);
}

TEST(DaemonTest, GoogDeviceSaveRestore) {
  TestDaemon test_daemon;

  IotaDaemon* iota_daemon = test_daemon.daemon();

  GoogDevice_State device_state{"name_a",     "serial_a",  "id_a",
                                "location_a", "version_a", "descr_a"};

  EXPECT_EQ(kIotaStatusSuccess,
            iota_daemon_write_device_state(iota_daemon, &device_state));

  strcpy(device_state.name, "something else");

  EXPECT_EQ(kIotaStatusSuccess,
            iota_daemon_read_device_state(iota_daemon, &device_state));

  EXPECT_STREQ("name_a", device_state.name);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
