// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/string_util.h"

#include <vector>

namespace iota {
namespace testing {

std::string StringPrintf(const char* fmt, ...) {
  std::vector<char> buf(128);

  // Keep trying until the buffer is big enough.
  while (1) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf.data(), buf.size(), fmt, ap);
    va_end(ap);

    if (n < 0) {
      return "";
    }

    if (n < static_cast<int>(buf.size())) {
      return std::string(buf.data(), n);
    } else {
      buf.resize(n + 1);
    }
  }
}

}  // namespace testing
}  // namespace iota
