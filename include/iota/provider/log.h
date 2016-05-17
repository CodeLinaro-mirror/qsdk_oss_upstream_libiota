// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_PROVIDER_LOG_H_
#define LIBIOTA_INCLUDE_IOTA_PROVIDER_LOG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>

/**
 * Prints variable argument list based on format.
 * Returns the number of printed characters.
 */
typedef int (*IotaLog)(const char* format, va_list args);

void iota_set_log_function(IotaLog log);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_LOG_H_
