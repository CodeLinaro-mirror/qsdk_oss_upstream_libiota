// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_BUFFER_UTIL_H_
#define LIBIOTA_TEST_BUFFER_UTIL_H_

#include <string>

#include "iota/buffer.h"
#include "iota/const_buffer.h"

namespace testing {

std::string ToString(const IotaBuffer& buf);

std::string ToString(const IotaConstBuffer& buf);

}  // namespace testing

#endif  // LIBIOTA_TEST_BUFFER_UTIL_H_
