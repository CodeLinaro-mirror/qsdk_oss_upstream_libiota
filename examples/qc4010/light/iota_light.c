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

#include "examples/qc4010/common/dev_framework.h"

#include "iota/alloc.h"
#include "iota/provider/log.h"
#include "iota/trait/gen/goog_device.h"
#include "iota/trait/gen/goog_light_device.h"

#include "platform/qc4010/daemon.h"
#include "platform/qc4010/qc_log.h"

#include "base.h"
#include "qcom_system.h"
#include "targaddrs.h"

#include "threadx/tx_api.h"

/** Sets the on off trait state and the led state. */
static void light_set_state_(GoogOnOff* on_off, GoogOnOff_OnOffState state) {
  QC_IOTA_LOG(" _");
  QC_IOTA_LOG("(%c)", (state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  QC_IOTA_LOG(" =");

  QC_IOTA_LOG("turning light %s",
              (state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));

  GoogOnOff_State on_off_state = {.state = state};
  GoogOnOff_set_state(on_off, &on_off_state);
}

/**
 * Handles the GoogDevice.SetConfig trait callback. The libiota framework
 * handles all serialization and deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 * @param user_data is the callers context.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
static IotaTraitCallbackStatus device_setconfig_(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* errors,
    void* user_data) {
  GoogDevice_State device_state;
  GoogDevice_get_state(self, &device_state);

  strncpy(device_state.name, params->name, sizeof(device_state.name));
  strncpy(device_state.location, params->location,
          sizeof(device_state.location));
  strncpy(device_state.description, params->description,
          sizeof(device_state.description));

  IotaStatus status =
      iota_daemon_write_device_state(g_iota_daemon, &device_state);
  if (!is_iota_status_success(status)) {
    QC_IOTA_LOG("Error saving device state: %d\n", status);
    return kIotaTraitCallbackStatusFailure;
  }
  GoogDevice_set_state(self, &device_state);

  return kIotaTraitCallbackStatusSuccess;
}

/**
 * Handles the GoogOnOff.SetConfig trait callback.  The libiota framework
 * handles all serialization and deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  light_set_state_(self, params->state);
  return kIotaTraitCallbackStatusSuccess;
}

IotaDaemon* build_daemon(void) {
  QC_IOTA_LOG("Inside build_daemon_");

  GoogLightDevice* light =
      GoogLightDevice_create(GOOG_LIGHT_DEVICE_WITHOUT_OPTIONAL_COMPONENTS, NULL);
  GoogDevice* device_trait = GoogLightDevice_get_device(light);
  GoogDevice_set_callbacks(
      device_trait, (GoogDevice_Handlers){.set_config = &device_setconfig_});
  GoogOnOff* on_off = GoogLightDevice_get_power_switch(light);

  GoogOnOff_set_callbacks(
      on_off, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  light_set_state_(on_off, GoogOnOff_ON_OFF_STATE_OFF);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)light, (IotaModelManifestId){"AIAAA"});

  // TODO(jmccullough): Read keys from somewhere.
  // Keys owners:
  //   avakulenko@google.com
  //   gene@chromium.org
  //   vitalybuka@chromium.org
  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = "AIzaSyACK3oZtmIylUKXiTMqkZqfuRiCgQmQSAQ",
      .oauth2_client_id =
          "338428340000-vkb4p6h40c7kja1k3l70kke8t615cjit.apps."
          "googleusercontent.com",
      .oauth2_client_secret = "LS_iPYo_WIOE0m2VnLdduhnx",
  };

  g_iota_daemon = qc_iota_daemon_create(iota_device, "light", &oauth2_keys);

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  GoogDevice_State device_state = {};
  if (!is_iota_status_success(
          iota_daemon_read_device_state(g_iota_daemon, &device_state))) {
    // Set defaults if the read failed.
    strcpy(device_state.name, "QAL");
    strcpy(device_state.description, "QAL 9000");
  }

  // Set fixed hardware values.
  strcpy(device_state.hardware_id, "QAL 9000 v1.0");
  strcpy(device_state.serial_number, "1");
  strcpy(device_state.firmware_version, "v0.91beta");
  GoogDevice_set_state(device_trait, &device_state);

  qc_iota_daemon_set_connected(g_iota_daemon, g_is_qc_iota_dev_connected);
  return g_iota_daemon;
}
