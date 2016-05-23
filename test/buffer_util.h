// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_BUFFER_UTIL_H_
#define LIBIOTA_TEST_BUFFER_UTIL_H_

#include <stdint.h>
#include <string>
#include <vector>

#include "iota/buffer.h"
#include "iota/const_buffer.h"

namespace iota {
namespace testing {

/**
 * Helper class to simplify passing values between interfaces that expect
 * IotaBuffer/IotaConstBuffer.
 */
class TestBuffer {
 public:
  /** Creates a buffer with a backing array. */
  TestBuffer();

  /** Copies the data to the internal array. */
  explicit TestBuffer(const std::string& s);

  /** Creates a buffer with a n-byte backing array. */
  explicit TestBuffer(size_t n);

  /** Returns a reference to a IotaBuffer referencing the backing data. */
  IotaBuffer& buf();

  /** Returns a const reference to the backing buffer. */
  const IotaBuffer& buf() const;

  /** Returns a const reference to the backing IotaConstBuffer. */
  const IotaConstBuffer& const_buf() const;

  /** Returns the size of the backing buffer. */
  size_t size();

  /** Returns a copy of the data as a string. */
  std::string ToString() const;

  /** Resets the underlying data to zero. */
  void reset();

 private:
  std::vector<uint8_t> data_;
  IotaBuffer buf_;
  IotaConstBuffer const_buf_;
};

std::string ToString(const IotaBuffer& buf);

std::string ToString(const IotaConstBuffer& buf);

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_BUFFER_UTIL_H_
