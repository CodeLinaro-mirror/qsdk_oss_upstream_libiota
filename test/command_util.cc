// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/command_util.h"

#include <assert.h>

namespace iota {
namespace testing {

IotaTraitCommandContext ParseCommandContextOrDie(
    const IotaConstBuffer* command_json) {
  IotaTraitCommandContext command_context = {};
  IotaStatus parse_status =
      iota_trait_command_context_parse_json(&command_context, command_json);
  assert(is_iota_status_success(parse_status));
  return command_context;
}

}  // namespace testing
}  // namespace iota
