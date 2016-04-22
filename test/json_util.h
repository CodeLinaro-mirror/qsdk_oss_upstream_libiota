// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_JSON_UTIL_H_
#define LIBIOTA_TEST_JSON_UTIL_H_

#include <string>

namespace iota {
namespace testing {

/** Removes unquoted whitespace from a json string. */
std::string CompactJson(std::string json);

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_JSON_UTIL_H_
