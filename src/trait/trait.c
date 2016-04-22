// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/trait/trait.h"

const char* iota_trait_get_name(const IotaTrait* trait) {
  return trait->name;
}

const char* iota_trait_get_type_name(const IotaTrait* trait) {
  return trait->type_name;
}

IotaJsonValue iota_trait_get_schema(const IotaTrait* trait) {
  return trait->schema;
}

bool iota_trait_encode_state(IotaJsonObjectCallbackContext* context,
                             const void* trait) {
  const IotaTrait* trait_ptr = (const IotaTrait*)trait;
  return trait_ptr->vtable->get_state(context, trait_ptr);
}

IotaStatus iota_trait_dispatch_command(IotaTrait* trait,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result_buffer) {
  // TODO(jmccullough): Add output buffer.
  // TODO(jmccullouh): Hook into trait specific parsing and handoff.
  return kIotaStatusSuccess;
}
