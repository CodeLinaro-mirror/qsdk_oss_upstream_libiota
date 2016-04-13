// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/light.h"

#include "src/trait/trait.h"

struct LightTrait_ {
  IotaTrait base;
};

static void execute_(IotaTrait* trait, const char* name, char* reply_buf,
                     size_t reply_buf_size) {}

static void get_state_(IotaTrait* trait, char* reply_buf,
                       size_t reply_buf_size) {}

LightTrait* light_trait_create() {
  LightTrait* light = (LightTrait*)malloc(sizeof(LightTrait));

  *light = (LightTrait){
      .base =
          (IotaTrait){
              .execute = &execute_, .get_state = &get_state_,
          },
  };

  return light;
}
