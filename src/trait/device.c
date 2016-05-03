// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/device.h"

#include "src/trait/trait.h"
#include "src/json_encoder.h"

static const char kDeviceTraitName[] = "device";
static const char kDeviceTraitSchema[] =
    "{\"commands\":{\"setConfig\":{\"minimalRole\":\"user\",\"parameters\":{"
    "\"name\":{\"type\":\"string\"},\"description\":{\"type\":\"string\"},"
    "\"location\":{\"type\":\"string\"}}}},\"state\":{"
    "\"name\":{\"type\":\"string\",\"isRequired\":true},\"description\":{"
    "\"type\":\"string\",\"isRequired\":true},\"location\":{\"type\":"
    "\"string\"},\"hardwareId\":{\"type\":\"string\",\"isRequired\":true},"
    "\"serialNumber\":{\"type\":\"string\",\"isRequired\":true},"
    "\"firmwareVersion\":{\"type\":\"string\",\"isRequired\":true}}}";

struct IotaDeviceTrait_ {
  IotaTrait base;
};

static void dispatch_(IotaTrait* trait,
                      IotaTraitCommandContext* command,
                      IotaBuffer* result) {}

static bool encode_state_(const IotaTrait* trait,
                          IotaJsonObjectCallbackContext* context) {
  IotaJsonObjectPair name =
      iota_json_object_pair("name", iota_json_string("HAL"));
  IotaJsonObjectPair description =
      iota_json_object_pair("description", iota_json_string("HAL 9000"));
  IotaJsonObjectPair hardware_id =
      iota_json_object_pair("hardwareId", iota_json_string("HAL 9000 v1.0"));
  IotaJsonObjectPair serial_number =
      iota_json_object_pair("serialNumber", iota_json_string("1"));
  IotaJsonObjectPair firmware_version =
      iota_json_object_pair("firmwareVersion", iota_json_string("v0.9beta"));
  return iota_json_object_callback_append(context, &name) &&
         iota_json_object_callback_append(context, &description) &&
         iota_json_object_callback_append(context, &hardware_id) &&
         iota_json_object_callback_append(context, &serial_number) &&
         iota_json_object_callback_append(context, &firmware_version);
}

static const IotaTraitVtable device_vtable = {.dispatch = &dispatch_,
                                              .encode_state = &encode_state_};

IotaDeviceTrait* iota_device_trait_create(const char* name) {
  IotaDeviceTrait* device = (IotaDeviceTrait*)malloc(sizeof(IotaDeviceTrait));

  *device = (IotaDeviceTrait){
      .base = iota_trait_create(&device_vtable, name, kDeviceTraitName,
                                iota_json_raw(kDeviceTraitSchema)),
  };

  return device;
}
