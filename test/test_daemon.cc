// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/test_daemon.h"

namespace testing {

constexpr const char TestDaemon::kApiKey[];
constexpr const char TestDaemon::kClientId[];

TestDaemon::TestDaemon() {
  onoff_ = iota_onoff_trait_create("switch");

  IotaTrait* traits[] = {(IotaTrait*)onoff_};

  daemon_ = iota_daemon_create(traits, iota_traits_count(sizeof(traits)));

  // TODO(jmccullough): Settings loader hook.
  IotaSettings* device_settings = settings();
  device_settings->oauth2_api_key = kApiKey;
  device_settings->oauth2_client_id = kClientId;
}

TestDaemon::~TestDaemon() {
  iota_daemon_destroy(daemon_);
}

IotaDaemon* TestDaemon::daemon() {
  return daemon_;
}

IotaDevice* TestDaemon::device() {
  return iota_daemon_get_device(daemon_);
}

IotaSettings* TestDaemon::settings() {
  return iota_daemon_get_settings(daemon_);
}

}  // namespace testing
