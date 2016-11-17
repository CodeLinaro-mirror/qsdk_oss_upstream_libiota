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

#include "test/test_daemon.h"

#include "src/cloud/gcm_state_machine.h"
#include "src/cloud/weave_state_machine.h"
#include "test/json_util.h"
#include "test/string_util.h"

using ::testing::_;

static IotaTraitCallbackStatus on_off_set_config_handler(
    GoogOnOff* on_off_trait,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* error,
    void* user_data) {
  iota::testing::TestDaemon* daemon =
      static_cast<iota::testing::TestDaemon*>(user_data);

  return daemon->on_off_handler().SetConfig(on_off_trait, params, result,
                                            error);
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

std::string TestDaemon::FullDeviceRegistration() {
  return CompactJson(R"'({
    "oauthClientId": "TEST_CLIENT_ID",
    "deviceDraft": {
      "traits": {
        "device":{
          "commands":{
            "setConfig":{
              "parameters":{
                "name":{"type":"string"},
                "location":{"type":"string"},
                "description":{"type":"string"}
              }
            }
          },
          "state":{
            "name":{"type":"string","isRequired":true},
            "location":{"type":"string"},
            "description":{"type":"string","isRequired":true},
            "serialNumber":{"type":"string","isRequired":true},
            "hardwareId":{"type":"string","isRequired":true},
            "firmwareVersion":{"type":"string","isRequired":true}
          }
        },
        "onOff": {
          "commands": {
            "setConfig": {
              "parameters": {
                "state": {
                  "type": "string",
                  "enum": ["on",
                  "off"]
                }
              }
            }
          },
          "state": {
            "state": {
              "type": "string",
              "enum": ["on",
              "off"],
              "isRequired": true
            }
          }
        },
        "brightness": {
          "commands": {
            "setConfig": {
              "parameters": {
                "brightness": {
                  "type": "number",
                  "maximum": 1.0,
                  "minimum": 0.0
                }
              }
            }
          },
          "state": {
            "brightness": {
              "type": "number",
              "maximum": 1.0,
              "minimum": 0.0,
              "isRequired": true
            }
          }
        }
      },
      "components": {
        "device": {
          "traits":["device"],
          "state":{
            "device":{
              "name":"test_device",
              "location":"test_location",
              "description":"test_desc",
              "serialNumber":"test_serial",
              "hardwareId":"test_id",
              "firmwareVersion":"test_ver"
            }
          }
        },
        "powerSwitch": {
          "traits": ["onOff"],
          "state": {
            "onOff": {
              "state": "on"
            }
          }
        },
        "dimmer": {
          "traits": ["brightness"],
          "state": {
            "brightness": {
              "brightness": 0.000000
            }
          }
        }
      },
      "modelManifestId": "AIAAA",
      "uiDeviceKind": "light",
      "channel": {
        "supportedType": "pull"
      }
    }
  })'");
}

std::string TestDaemon::FullDeviceUpdate() {
  return CompactJson(R"'({
    "traits": {
      "device":{
        "commands":{
          "setConfig":{
            "parameters":{
              "name":{"type":"string"},
              "location":{"type":"string"},
              "description":{"type":"string"}
            }
          }
        },
        "state":{
          "name":{"type":"string","isRequired":true},
          "location":{"type":"string"},
          "description":{"type":"string","isRequired":true},
          "serialNumber":{"type":"string","isRequired":true},
          "hardwareId":{"type":"string","isRequired":true},
          "firmwareVersion":{"type":"string","isRequired":true}
        }
      },
      "onOff": {
        "commands": {
          "setConfig": {
            "parameters": {
              "state": {
                "type": "string",
                "enum": ["on", "off"]
              }
            }
          }
        },
        "state": {
          "state": {
            "type": "string",
            "enum": ["on",
            "off"],
            "isRequired": true
          }
        }
      },
      "brightness": {
        "commands": {
          "setConfig": {
            "parameters": {
              "brightness": {
                "type": "number",
                "maximum": 1.0,
                "minimum": 0.0
              }
            }
          }
        },
        "state": {
          "brightness": {
            "type": "number",
            "maximum": 1.0,
            "minimum": 0.0,
            "isRequired": true
          }
        }
      }
    },
    "components": {
      "device": {
        "traits":["device"],
        "state":{
          "device":{
            "name":"test_device",
            "location":"test_location",
            "description":"test_desc",
            "serialNumber":"test_serial",
            "hardwareId":"test_id",
            "firmwareVersion":"test_ver"
           }
        }
      },
      "powerSwitch": {
        "traits": ["onOff"],
        "state": {
          "onOff": {
            "state": "on"
          }
        }
      },
      "dimmer": {
        "traits": ["brightness"],
        "state": {
          "brightness": {
            "brightness": 0.000000
          }
        }
      }
    },
    "modelManifestId": "AIAAA",
    "uiDeviceKind": "light",
    "channel": {
      "supportedType": "pull"
    }
  })'");
}

std::string TestDaemon::OnOffStateUpdate(GoogOnOff_OnOffState state) {
  return CompactJson(
      StringPrintf(R"'({
        "components":{
          "powerSwitch":{
            "traits":["onOff"],
            "state":{"onOff":{"state":"%s"}}
          }
        }
      })'",
                   (state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off")));
}

std::string TestDaemon::OnOffPatchStateUpdate(GoogOnOff_OnOffState state) {
  return CompactJson(
      StringPrintf(R"'({
        "patches": [
          {
            "component": "powerSwitch",
            "patch": {
                "onOff":{"state":"%s"}
            }
          }
        ]
      })'",
                   (state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off")));
}

std::string TestDaemon::OnOffBrightnessPatchStateUpdate(
    GoogOnOff_OnOffState onoff_state,
    GoogBrightness_State* brightness_state) {
  return CompactJson(
      StringPrintf(R"'({
        "patches": [
          {
            "component": "powerSwitch",
            "patch": {
                "onOff":{"state":"%s"}
            }
          },
          {
            "component": "dimmer",
            "patch": {
                "brightness":{"brightness":%f}
            }
          }
        ]
      })'",
                   (onoff_state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"),
                   IOTA_MAP_GET(brightness_state, brightness)));
}

std::string TestDaemon::DeviceChannelUpdate(
    IotaWeaveCloudDeviceChannelType device_channel_type,
    std::string gcm_registration_id) {
  if (device_channel_type == kIotaWeaveCloudDeviceChannelTypeGcm) {
    return CompactJson(StringPrintf(
        R"'({"channel":{
          "supportedType":"gcm",
          "gcmRegistrationId":"%s",
          "gcmSenderId":"800881107873"}})'",
        gcm_registration_id.c_str()));
  }
  return CompactJson(R"'({
    "channel": {
      "supportedType": "pull"
    }
  })'");
}

std::string TestDaemon::GcmRegistrationToken(std::string token) {
  return CompactJson(StringPrintf(
      R"'({"token":"%s"})'", token.c_str()));
}

TestDaemon::TestDaemon() : TestDaemon(nullptr) {}

TestDaemon::TestDaemon(TraitCreationFunction trait_creator)
    : trait_creator_(std::move(trait_creator)) {
  Reset();
  ON_CALL(on_off_handler(), SetConfig(_, _, _, _))
      .WillByDefault(::testing::Return(kIotaTraitCallbackStatusSuccess));
}

TestDaemon::~TestDaemon() {
  if (daemon_ != nullptr) {
    iota_daemon_destroy(daemon_);
  }
}

void TestDaemon::Reset() {
  if (daemon_ != nullptr) {
    iota_daemon_destroy(daemon_);
  }

  std::vector<IotaTrait*> traits = trait_creator_ != nullptr
                                       ? trait_creator_()
                                       : CreateOnOffAndBrightnessTraits();

  IotaProviders providers = {};
  providers.time = time_.provider();
  providers.httpc = httpc_.provider();
  providers.storage = storage_.provider();

  IotaOauth2Keys oauth2_keys = {};

  // The daemon will take ownership of this device.
  IotaDevice* device =
      iota_device_create(traits.data(), traits.size(), kIotaDeviceKindLight,
                         (IotaModelManifestId){"AIAAA"});

  daemon_ =
      host_iota_daemon_create_with_providers(device, &oauth2_keys, providers);

  GoogDevice* goog_device = iota_daemon_get_goog_device(daemon_);
  GoogDevice_State* device_state = GoogDevice_get_state(goog_device);
  IOTA_MAP_SET(device_state, name, "test_device");
  IOTA_MAP_SET(device_state, location, "test_location");
  IOTA_MAP_SET(device_state, description, "test_desc");
  IOTA_MAP_SET(device_state, serial_number, "test_serial");
  IOTA_MAP_SET(device_state, hardware_id, "test_id");
  IOTA_MAP_SET(device_state, firmware_version, "test_ver");

  // TODO(jmccullough): Settings loader hook.
  IotaSettings* device_settings = settings();
  device_settings->oauth2_keys.oauth2_api_key = kApiKey;
  device_settings->oauth2_keys.oauth2_client_id = kClientId;
  device_settings->oauth2_keys.oauth2_client_secret = kClientSecret;
  strncpy(settings()->gcm_registration_id, kTestGcmRegistrationId,
          sizeof(kTestGcmRegistrationId));
}

void TestDaemon::SetConnected(bool is_connected) {
  httpc_.SetConnected(is_connected);
}

void TestDaemon::ClearOnOffCallbacks() {
  GoogOnOff_set_callbacks(onoff_, NULL, (GoogOnOff_Handlers){0});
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

void TestDaemon::set_refresh_token(const std::string& token) {
  strncpy(settings()->oauth2_refresh_token, token.c_str(),
          sizeof(settings()->oauth2_refresh_token));
}

void TestDaemon::RunUntilInactive() {
  while (RunOnce()) {
  }
}

bool TestDaemon::RunOnce() {
  return httpc_.RunOnce() || iota_weave_cloud_run_once(daemon_->cloud);
}

void TestDaemon::FakeOAuthRegister(time_t access_expiration_time) {
  cloud()->state = kIotaWeaveCloudStateRegistrationComplete;
  cloud()->oauth_state = kIotaWeaveCloudOAuthStateReady;
  strcpy(settings()->device_id, kTestDeviceId);
  strcpy(settings()->oauth2_refresh_token, kTestOAuthRefreshToken);
  strcpy(settings()->oauth2_access_token, kTestOAuthRefreshToken);
  settings()->oauth2_expiration_time = access_expiration_time;
}

void TestDaemon::FakeGcmReset() {
  iota_gcm_state_set_unknown(&cloud()->gcm_fsm);
}

void TestDaemon::FakeGcmRegister() {
  iota_gcm_state_set_disconnected(&cloud()->gcm_fsm);
}

void TestDaemon::FakeGcmConnect() {
  iota_gcm_state_set_connected(&cloud()->gcm_fsm);
}

void TestDaemon::FakeGcmDisable() {
  iota_gcm_state_set_registration_pending(&cloud()->gcm_fsm);
  iota_weave_cloud_device_set_channel_type(
      cloud(), kIotaWeaveCloudDeviceChannelTypePull);
}

void TestDaemon::FakeGcmSynchronization() {
  cloud()->gcm_fsm.queue_desynchronized = false;
}

void TestDaemon::SetMaximalGoogDeviceState() {
  GoogDevice_State* device_state = GoogDevice_get_state(goog_device());

  // The IOTA_MAP_SET will fill as much of the string as possible, so we just
  // need a buffer that is as big as the largest piece of device state.
  char buf[GoogDevice_State_SIZEOF_DESCRIPTION] = {};
  memset(buf, 'a', sizeof(buf) - 1);

  IOTA_MAP_SET(device_state, name, buf);
  IOTA_MAP_SET(device_state, description, buf);
  IOTA_MAP_SET(device_state, location, buf);
  IOTA_MAP_SET(device_state, serial_number, buf);
  IOTA_MAP_SET(device_state, firmware_version, buf);
  IOTA_MAP_SET(device_state, hardware_id, buf);
}

void TestDaemon::SetWeaveScratchBufferCapacity(size_t capacity) {
  assert(capacity <= iota_buffer_get_capacity(&cloud()->scratch_buf));
  cloud()->scratch_buf = iota_buffer(cloud()->scratch_buf.bytes, 0, capacity);
}

std::vector<IotaTrait*> TestDaemon::CreateOnOffAndBrightnessTraits() {
  onoff_ = GoogOnOff_create("powerSwitch");
  IOTA_MAP_SET(GoogOnOff_get_state(onoff_), state, GoogOnOff_ON_OFF_STATE_ON);

  brightness_ = GoogBrightness_create("dimmer");
  IOTA_MAP_SET(GoogBrightness_get_state(brightness_), brightness, 0.0);

  GoogOnOff_set_callbacks(
      onoff_, this,
      (GoogOnOff_Handlers){.set_config = on_off_set_config_handler});

  return {
      (IotaTrait*)onoff_, (IotaTrait*)brightness_,
  };
}

}  // namespace testing
}  // namepsace iota
