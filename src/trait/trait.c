// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/trait/trait.h"

#include "src/device.h"

IotaTrait iota_trait_create(const IotaTraitVtable* vtable,
                            const char* name,
                            const char* type_name,
                            IotaJsonValue schema,
                            void* user_data) {
  return (IotaTrait){
      .vtable = vtable,
      .name = name,
      .type_name = type_name,
      .schema = schema,
      .user_data = user_data,
  };
}

void iota_trait_notify_state_change(struct IotaTrait_* trait) {
  if (trait->parent_device != NULL) {
    trait->state_version =
        iota_device_notify_state_change_(trait->parent_device);
  } else {
    ++trait->state_version;
  }
}

const char* iota_trait_get_name(const IotaTrait* trait) {
  return trait->name;
}

const char* iota_trait_get_type_name(const IotaTrait* trait) {
  return trait->type_name;
}

IotaJsonValue iota_trait_get_schema(const IotaTrait* trait) {
  return trait->schema;
}

IotaStateVersion iota_trait_get_state_version(const IotaTrait* trait) {
  return trait->state_version;
}

bool iota_trait_encode_state(IotaJsonObjectCallbackContext* context,
                             const void* trait) {
  const IotaTrait* trait_ptr = (const IotaTrait*)trait;
  return trait_ptr->vtable->encode_state(trait_ptr, context);
}

uint32_t iota_trait_get_subtrait_count(const IotaTrait* trait) {
  uint32_t index = 0;
  while (iota_trait_get_subtrait(trait, index)) {
    index++;
  }

  return index;
}

IotaTrait* iota_trait_get_subtrait(const IotaTrait* trait, uint32_t index) {
  return trait->vtable->get_subtrait(trait, index);
}

IotaStatus iota_trait_dispatch_command(IotaTrait* trait,
                                       IotaTraitCommandContext* command,
                                       IotaBuffer* result_buffer) {
  return trait->vtable->dispatch(trait, command, result_buffer);
}
