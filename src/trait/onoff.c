// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/onoff.h"

#include "src/trait/trait.h"

struct IotaOnOffTrait_ {
  IotaTrait base;
};

static void execute_(IotaTrait* trait,
                     const char* name,
                     char* reply_buf,
                     size_t reply_buf_size) {}

static void get_state_(IotaTrait* trait,
                       char* reply_buf,
                       size_t reply_buf_size) {}

static const IotaTraitVtable onoff_vtable = {.execute = &execute_,
                                             .get_state = &get_state_};

IotaOnOffTrait* iota_onoff_trait_create(const char* name) {
  IotaOnOffTrait* onoff = (IotaOnOffTrait*)malloc(sizeof(IotaOnOffTrait));

  *onoff = (IotaOnOffTrait){
      .base = iota_trait_create(&onoff_vtable, name),
  };

  return onoff;
}
