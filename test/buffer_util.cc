// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/buffer_util.h"

namespace testing {

std::string ToString(const IotaBuffer& buf) {
  uint8_t* bytes;
  size_t length;
  size_t capacity;

  iota_buffer_get_bytes(&buf, &bytes, &length, &capacity);
  return std::string(reinterpret_cast<const char*>(bytes), length);
}

std::string ToString(const IotaConstBuffer& buf) {
  const uint8_t* bytes;
  size_t length;

  iota_const_buffer_get_bytes(&buf, &bytes, &length);
  return std::string(reinterpret_cast<const char*>(bytes), length);
}

}  // namespace testing
