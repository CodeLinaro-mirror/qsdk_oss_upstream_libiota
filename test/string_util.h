// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_STRING_UTIL_H_
#define LIBIOTA_TEST_STRING_UTIL_H_

#include <string>

#include <stdarg.h>

#ifdef __GNUC__
#define IOTA_PRINTFLIKE(n_, m_) __attribute__((format(printf, n_, m_)))
#else
#define IOTA_PRINTFLIKE(n_, m_)
#endif

namespace iota {
namespace testing {

/** Prints the parameters into a string. */
std::string StringPrintf(const char* fmt, ...) IOTA_PRINTFLIKE(1, 2);

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_STRING_UTIL_H_
