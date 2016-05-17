// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_MW_LOG_H_
#define LIBIOTA_PLATFORM_MW_LOG_H_

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

int mw_iota_log(const char* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_MW_LOG_H_
