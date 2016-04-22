// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/onoff.h"

#include "src/trait/trait.h"
#include "src/json_encoder.h"

static const char kOnOffTraitName[] = "onOff";
static const char kOnOffTraitSchema[] =
    "{\"commands\":{\"setConfig\":{\"minimalRole\":\"user\",\"parameters\":{"
    "\"state\":{\"type\":\"string\",\"enum\":[\"on\",\"off\"]}}}},\"state\":{"
    "\"state\":{\"type\":\"string\",\"enum\":[\"on\",\"off\"],\"isRequired\":"
    "true}}}";

struct IotaOnOffTrait_ {
  IotaTrait base;
};

static void dispatch_(IotaTrait* trait,
                      IotaTraitCommandContext* command,
                      IotaBuffer* result) {}

static void get_state_(IotaTrait* trait, IotaBuffer* result_buffer) {}

static const IotaTraitVtable onoff_vtable = {.dispatch = &dispatch_,
                                             .get_state = &get_state_};

IotaOnOffTrait* iota_onoff_trait_create(const char* name) {
  IotaOnOffTrait* onoff = (IotaOnOffTrait*)malloc(sizeof(IotaOnOffTrait));

  *onoff = (IotaOnOffTrait){
      .base = iota_trait_create(&onoff_vtable, name, kOnOffTraitName,
                                iota_json_raw(kOnOffTraitSchema)),
  };

  return onoff;
}
