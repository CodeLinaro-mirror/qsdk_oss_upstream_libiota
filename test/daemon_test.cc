/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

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

  IotaDevice* device = iota_device_create(NULL, 0, kIotaDeviceKindLight,
                                          (IotaModelManifestId){"AIAAA"});

  IotaDaemon* daemon =
      host_iota_daemon_create_with_providers(device, &oauth2_keys, providers);

  iota_daemon_destroy(daemon);
}

TEST(DaemonTest, GoogDeviceSaveRestore) {
  TestDaemon test_daemon;

  IotaDaemon* iota_daemon = test_daemon.daemon();

  GoogDevice_State device_state = {};
  GoogDevice_State_init(&device_state, NULL, NULL);

  IOTA_MAP_SET(&device_state, name, "name_a");
  IOTA_MAP_SET(&device_state, serial_number, "serial_a");
  IOTA_MAP_SET(&device_state, hardware_id, "id_a");
  IOTA_MAP_SET(&device_state, location, "location_a");
  IOTA_MAP_SET(&device_state, firmware_version, "version_a");
  IOTA_MAP_SET(&device_state, description, "descr_a");

  EXPECT_EQ(kIotaStatusSuccess,
            iota_daemon_write_device_state(iota_daemon, &device_state));

  IOTA_MAP_SET(&device_state, name, "something else");

  EXPECT_EQ(kIotaStatusSuccess,
            iota_daemon_read_device_state(iota_daemon, &device_state));

  EXPECT_STREQ(IOTA_MAP_GET(&device_state, name), "name_a");
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
