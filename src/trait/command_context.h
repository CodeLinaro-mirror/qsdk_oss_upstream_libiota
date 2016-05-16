// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_TRAIT_COMMAND_CONTEXT_H_
#define LIBIOTA_SRC_TRAIT_COMMAND_CONTEXT_H_

#include "iota/trait/command_context.h"

#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/status.h"
#include "third_party/jsmn/jsmn.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_COMMAND_TOKENS 256

struct IotaTraitCommandContext_ {
  IotaJsonContext json_context;
  IotaConstBuffer command_id;
  IotaConstBuffer component_name;
  IotaConstBuffer command_name;
  IotaConstBuffer queue_state;
  int parameter_index;
};

IotaStatus iota_trait_command_context_parse_json(
    IotaTraitCommandContext* command_context,
    const IotaConstBuffer* command_json);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_TRAIT_COMMAND_CONTEXT_H_
