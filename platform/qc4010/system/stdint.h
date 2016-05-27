// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_QC_SYSTEM_STDINT_H_
#define LIBIOTA_PLATFORM_QC_SYSTEM_STDINT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include_next <stdint.h>
#include "basetypes.h"
typedef A_UINT64 uint64_t;
typedef A_INT64 int64_t;

#ifdef __cplusplus
}
#endif

#endif  // end of LIBIOTA_PLATFORM_QC_STDINT_H_
