// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_QC_SYSTEM_INTTYPES_H_
#define LIBIOTA_PLATFORM_QC_SYSTEM_INTTYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned long long uintmax_t;
typedef long long intmax_t;

#include_next <inttypes.h>

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_QC_INTTYPES_H_
