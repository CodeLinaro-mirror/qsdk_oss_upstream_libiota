// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/test_daemon.h"

#include "src/cloud/gcm_state_machine.h"
#include "test/json_util.h"
#include "test/string_util.h"

extern "C" {

static IotaStatus set_config_handler(GoogOnOff* on_off_trait,
                                     GoogOnOff_SetConfig_Params* params,
                                     GoogOnOff_SetConfig_Results* result,
                                     GoogOnOff_Errors* error) {
  return kIotaStatusSuccess;
}
}

namespace iota {
namespace testing {

constexpr const char TestDaemon::kApiKey[];
constexpr const char TestDaemon::kClientId[];
constexpr const char TestDaemon::kClientSecret[];
constexpr const char TestDaemon::kTestDeviceId[];
constexpr const char TestDaemon::kTestOAuthRefreshToken[];
constexpr const char TestDaemon::kTestOAuthAccessToken[];
constexpr const char TestDaemon::kTestGcmRegistrationId[];

std::string TestDaemon::FullStateUpdate() {
  return CompactJson(R"'({
    "components":{
      "switch":{
        "traits":["onOff"],
        "state":{"onOff":{"state":"on"}}
      },
      "dimmer":{
        "traits":["brightness"],
        "state":{"brightness":{"brightness":0.000000}}
      }
    }
  })'");
}

std::string TestDaemon::OnOffStateUpdate(GoogOnOff_OnOffState state) {
  return CompactJson(
      StringPrintf(R"'({
        "components":{
          "switch":{
            "traits":["onOff"],
            "state":{"onOff":{"state":"%s"}}
          }
        }
      })'",
                   (state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off")));
}

TestDaemon::TestDaemon(bool add_handlers) {
  Reset(add_handlers);
}

TestDaemon::~TestDaemon() {
  if (daemon_ != nullptr) {
    iota_daemon_destroy(daemon_);
  }
}

void TestDaemon::Reset(bool add_handlers) {
  if (daemon_ != nullptr) {
    iota_daemon_destroy(daemon_);
  }

  onoff_ = GoogOnOff_create("switch");

  GoogOnOff_set_state(onoff_,
                      (GoogOnOff_State){.state = GoogOnOff_ON_OFF_STATE_ON});

  brightness_ = GoogBrightness_create("dimmer");

  if (add_handlers) {
    GoogOnOff_set_callbacks(
        onoff_, (GoogOnOff_Handlers){.set_config = set_config_handler});
  }

  IotaTrait* traits[] = {
      (IotaTrait*)onoff_, (IotaTrait*)brightness_,
  };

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
}

IotaWeaveCloud* TestDaemon::cloud() {
  return iota_daemon_get_weave_cloud(daemon_);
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

void TestDaemon::FakeOAuthRegister(time_t access_expiration_time) {
  cloud()->state = kIotaWeaveCloudStateRegistrationComplete;
  strcpy(settings()->device_id, kTestDeviceId);
  strcpy(settings()->oauth2_refresh_token, kTestOAuthRefreshToken);
  strcpy(settings()->oauth2_access_token, kTestOAuthRefreshToken);
  settings()->oauth2_expiration_time = access_expiration_time;
}

void TestDaemon::FakeGcmRegister() {
  iota_gcm_state_disconnected(&cloud()->gcm_fsm);
  strcpy(settings()->gcm_registration_id, kTestGcmRegistrationId);
}

}  // namespace testing
}  // namepsace iota
