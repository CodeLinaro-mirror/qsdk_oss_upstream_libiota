// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/test_daemon.h"

namespace iota {
namespace testing {

constexpr const char TestDaemon::kApiKey[];
constexpr const char TestDaemon::kClientId[];
constexpr const char TestDaemon::kClientSecret[];

TestDaemon::TestDaemon() {
  Reset();
}

TestDaemon::~TestDaemon() {
  if (daemon_ != nullptr) {
    iota_daemon_destroy(daemon_);
  }
}

void TestDaemon::Reset() {
  onoff_ = iota_onoff_trait_create("switch");

  IotaTrait* traits[] = {(IotaTrait*)onoff_};

  IotaDaemonProviders providers = {};
  providers.time = time_.provider();
  providers.httpc = httpc_.provider();
  providers.storage = storage_.provider();

  daemon_ = iota_daemon_create_with_providers(
      traits, iota_traits_count(sizeof(traits)), "test", providers);

  // TODO(jmccullough): Settings loader hook.
  IotaSettings* device_settings = settings();
  device_settings->oauth2_api_key = kApiKey;
  device_settings->oauth2_client_id = kClientId;
  device_settings->oauth2_client_secret = kClientSecret;

  cloud_ = iota_weave_cloud(settings(), device(), httpc_.provider(),
                            time_.provider());
}

IotaWeaveCloud* TestDaemon::cloud() {
  return &cloud_;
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

void TestDaemon::set_refresh_token(const char* refresh_token) {
  strncpy(settings()->oauth2_refresh_token, refresh_token,
          sizeof(settings()->oauth2_refresh_token));
}

void TestDaemon::RunUntilInactive() {
  while (RunOnce()) {
  }
}

bool TestDaemon::RunOnce() {
  return httpc_.RunOnce() || iota_daemon_run_once(daemon_);
}

void TestDaemon::FakeRegister(time_t access_expiration_time) {
  cloud()->state = kIotaWeaveCloudStateRegistrationComplete;
  settings()->oauth2_expiration_time = access_expiration_time;
}

}  // namespace testing
}  // namepsace iota
