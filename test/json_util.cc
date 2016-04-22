// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/json_util.h"

#include <algorithm>
#include <cctype>

namespace iota {
namespace testing {

/** Removes unquoted whitespace from a json string. */
std::string CompactJson(std::string json) {
  auto it = std::remove_if(json.begin(), json.end(),
                           [](char x) { return std::isspace(x); });
  json.erase(it, json.end());
  return json;
}

}  // namespace testing
}  // namespace iota
