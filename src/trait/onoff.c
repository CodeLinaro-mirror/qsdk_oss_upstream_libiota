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

const char kOnOffTraitConfigState[] = "state";

EnumConversion kOnOffStateTable[] = {
    {"on", ON_OFF_STATE_ON},
    {"off", ON_OFF_STATE_OFF},
};

const size_t kOnOffStateTableSize =
    sizeof(kOnOffStateTable) / sizeof(EnumConversion);

struct IotaOnOffTrait_ {
  IotaTrait base;
  OnOffStateValues state;
};

static void dispatch_(IotaTrait* trait,
                      IotaTraitCommandContext* command,
                      IotaBuffer* result) {
  // struct IotaOnOffTrait_ on_off_trait;

  // Parse command to get parameters
  //
  // Result hold the command result
}

static bool get_state_(const IotaTrait* trait,
                       IotaJsonObjectCallbackContext* context) {
  IotaJsonObjectPair state =
      iota_json_object_pair("state", iota_json_string("on"));
  return iota_json_object_callback_append(context, &state);
}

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
