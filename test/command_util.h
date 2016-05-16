// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_COMMAND_UTIL_H_
#define LIBIOTA_TEST_COMMAND_UTIL_H_

#include "iota/const_buffer.h"
#include "src/trait/command_context.h"

namespace iota {
namespace testing {

IotaTraitCommandContext ParseCommandContextOrDie(
    const IotaConstBuffer* command_json);

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_COMMAND_UTIL_H_
