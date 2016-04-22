// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/brightness.h"

#include "src/trait/trait.h"
#include "src/json_encoder.h"

static const char kBrightnessName[] = "brightness";
static const char kBrightnessSchema[] =
    "{\"commands\":{\"setConfig\":{\"minimalRole\":\"user\",\"parameters\":{"
    "\"brightness\":{\"type\":\"number\",\"minimum\":0.0,\"maximum\":1.0}}}},"
    "\"state\":{\"brightess\":{\"type\":\"number\",\"isRequired\":true,"
    "\"minimum\":0.0,\"maximum\":1.0}}}";

struct IotaBrightnessTrait_ {
  IotaTrait base;
};

static void dispatch_(IotaTrait* trait,
                      IotaTraitCommandContext* command,
                      IotaBuffer* result) {}

static bool get_state_(IotaJsonObjectCallbackContext* context,
                       const IotaTrait* trait) {
  // TODO(jmccullough): numerical encoding.
  return true;
}

static const IotaTraitVtable brightness_vtable = {.dispatch = &dispatch_,
                                                  .get_state = &get_state_};

IotaBrightnessTrait* iota_brightness_trait_create(const char* name) {
  IotaBrightnessTrait* brightness =
      (IotaBrightnessTrait*)malloc(sizeof(IotaBrightnessTrait));

  *brightness = (IotaBrightnessTrait){
      .base = iota_trait_create(&brightness_vtable, name, kBrightnessName,
                                iota_json_raw(kBrightnessSchema)),
  };

  return brightness;
}
