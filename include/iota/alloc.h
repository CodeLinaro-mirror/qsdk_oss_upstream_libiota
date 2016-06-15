// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_ALLOC_H_
#define LIBIOTA_INCLUDE_IOTA_ALLOC_H_

#ifdef __cplusplus
extern "C" {
#endif

/** Defines macros to get correct custom allocators across platforms. */

#ifdef __FREERTOS
#include <wm_os.h>
#define IOTA_ALLOC(size) os_mem_alloc(size)
#define IOTA_FREE(size) os_mem_free(size)
#elif __QCOM_IOTA_PLATFORM
#include <qcom/qcom_mem.h>
#define IOTA_ALLOC(size) qcom_mem_alloc(size)
#define IOTA_FREE(size) qcom_mem_free(size)
#else
#include <stdlib.h>
#define IOTA_ALLOC(size) malloc(size)
#define IOTA_FREE(size) free(size)
#endif

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_ALLOC_H_
