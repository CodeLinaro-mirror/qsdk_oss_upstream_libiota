// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/brightness.h"

#include "src/trait/trait.h"

struct IotaBrightnessTrait_ {
  IotaTrait base;
};

static void dispatch_(IotaTrait* trait,
                      IotaTraitCommandContext* command,
                      IotaBuffer* result) {}

static void get_state_(IotaTrait* trait, IotaBuffer* result_buffer) {}

static const IotaTraitVtable brightness_vtable = {.dispatch = &dispatch_,
                                                  .get_state = &get_state_};

IotaBrightnessTrait* iota_brightness_trait_create(const char* name) {
  IotaBrightnessTrait* brightness =
      (IotaBrightnessTrait*)malloc(sizeof(IotaBrightnessTrait));

  *brightness = (IotaBrightnessTrait){
      .base = iota_trait_create(&brightness_vtable, name),
  };

  return brightness;
}
