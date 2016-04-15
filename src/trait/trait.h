// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_TRAIT_TRAIT_H_
#define LIBIOTA_SRC_TRAIT_TRAIT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/trait/trait.h"

#include <stdlib.h>

typedef void (*IotaTraitExecute)(IotaTrait* trait,
                                 const char* command,
                                 char* reply_buf,
                                 size_t reply_buf_size);
typedef void (*IotaTraitGetState)(IotaTrait* trait,
                                  char* state_buf,
                                  size_t state_buf_size);
typedef void (*IotaTraitDestroy)(IotaTrait* trait);

typedef struct IotaTraitVtable {
  IotaTraitExecute execute;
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
