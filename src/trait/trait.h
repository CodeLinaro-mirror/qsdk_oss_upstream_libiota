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

#include "iota/buffer.h"
#include "iota/trait/command_context.h"

typedef void (*IotaTraitDispatch)(IotaTrait* trait,
                                  IotaTraitCommandContext* command,
                                  IotaBuffer* result);
typedef bool (*IotaTraitEncodeState)(const IotaTrait* trait,
                                     IotaJsonObjectCallbackContext* context);
typedef void (*IotaTraitDestroy)(IotaTrait* trait);

typedef struct IotaTraitVtable {
  IotaTraitDispatch dispatch;
  IotaTraitEncodeState encode_state;
  IotaTraitDestroy destroy;
} IotaTraitVtable;

struct IotaTrait_ {
  const IotaTraitVtable* vtable;
  const char* name;
  const char* type_name;
  IotaJsonValue schema;
};

static inline IotaTrait iota_trait_create(const IotaTraitVtable* vtable,
                                          const char* name,
                                          const char* type_name,
                                          IotaJsonValue schema) {
  return (IotaTrait){
      .vtable = vtable, .name = name, .type_name = type_name, .schema = schema};
}

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_TRAIT_TRAIT_H_
