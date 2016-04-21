// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/buffer_util.h"

namespace iota {
namespace testing {

TestBuffer::TestBuffer() : TestBuffer(512) {}

TestBuffer::TestBuffer(size_t n)
    : data_(n, 0),
      buf_(iota_buffer(data_.data(), 0, n)),
      const_buf_(iota_const_buffer(data_.data(), n)) {}

TestBuffer::TestBuffer(const std::string& s)
    : data_(s.begin(), s.end()),
      const_buf_(iota_const_buffer(data_.data(), s.size())) {}

IotaBuffer& TestBuffer::buf() {
  return buf_;
}

const IotaBuffer& TestBuffer::buf() const {
  return buf_;
}

const IotaConstBuffer& TestBuffer::const_buf() const {
  return const_buf_;
}

std::string TestBuffer::ToString() const {
  return testing::ToString(buf_);
}

void TestBuffer::reset() {
  iota_buffer_reset(&buf_);
}

std::string ToString(const IotaBuffer& buf) {
  uint8_t* bytes;
  size_t length;
  size_t capacity;

  iota_buffer_get_bytes(&buf, &bytes, &length, &capacity);
  return std::string(reinterpret_cast<const char*>(bytes), length);
}

std::string ToString(const TestBuffer& buf) {
  return ToString(buf.buf());
}

std::string ToString(const IotaConstBuffer& buf) {
  const uint8_t* bytes;
  size_t length;

  iota_const_buffer_get_bytes(&buf, &bytes, &length);
  return std::string(reinterpret_cast<const char*>(bytes), length);
}

}  // namespace testing
}  // namepsace iota
