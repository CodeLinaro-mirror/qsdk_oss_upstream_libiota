// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "platform/host/daemon.h"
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

}  //  namespace
}  //  namespace testing
}  //  namespace iota
