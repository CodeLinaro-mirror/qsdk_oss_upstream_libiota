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

static void get_state_(IotaTrait* trait, IotaBuffer* result_buffer) {}

static const IotaTraitVtable device_vtable = {.dispatch = &dispatch_,
                                              .get_state = &get_state_};

IotaDeviceTrait* iota_device_trait_create(const char* name) {
  IotaDeviceTrait* device = (IotaDeviceTrait*)malloc(sizeof(IotaDeviceTrait));

  *device = (IotaDeviceTrait){
      .base = iota_trait_create(&device_vtable, name, kDeviceTraitName,
                                iota_json_raw(kDeviceTraitSchema)),
  };

  return device;
}
