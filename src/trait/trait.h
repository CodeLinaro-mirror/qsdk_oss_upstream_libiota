// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_TRAIT_TRAIT_H_
#define LIBIOTA_SRC_TRAIT_TRAIT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/trait/command_context.h"
#include "iota/trait/trait.h"
#include "iota/buffer.h"

#include <stdlib.h>

typedef void (*IotaTraitDispatch)(IotaTrait* trait,
                                  IotaTraitCommandContext* command,
                                  IotaBuffer* result);
typedef void (*IotaTraitGetState)(IotaTrait* trait, IotaBuffer* result);
typedef void (*IotaTraitDestroy)(IotaTrait* trait);

typedef struct IotaTraitVtable {
  IotaTraitDispatch dispatch;
  IotaTraitGetState get_state;
  IotaTraitDestroy destroy;
} IotaTraitVtable;

struct IotaTrait_ {
  const IotaTraitVtable* vtable;
  const char* name;
};

static inline IotaTrait iota_trait_create(const IotaTraitVtable* vtable,
                                          const char* name) {
  return (IotaTrait){.vtable = vtable, .name = name};
}

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_TRAIT_TRAIT_H_
