// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_IOTA_ASSERT_H_
#define LIBIOTA_SRC_IOTA_ASSERT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <assert.h>

#include "src/log.h"
#include "src/macro.h"

#ifdef NDEBUG
#define IOTA_ASSERT(cond_, format_, ...)
#else
#define IOTA_ASSERT(cond_, format_, ...)    \
  IOTA_MACRO_BEGIN                          \
  if (!(cond_)) {                           \
    IOTA_LOG_ERROR(format_, ##__VA_ARGS__); \
    assert((cond_));                        \
  }                                         \
  IOTA_MACRO_END
#endif

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_IOTA_ASSERT_H_
