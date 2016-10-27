/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LIBIOTA_INCLUDE_IOTA_ALLOC_H_
#define LIBIOTA_INCLUDE_IOTA_ALLOC_H_

#ifdef __cplusplus
extern "C" {
#endif

/** Defines macros to get correct custom allocators across platforms. */

#ifdef __FREERTOS
#include <wm_os.h>
#define IOTA_ALLOC(size) os_mem_alloc(size)
#define IOTA_REALLOC(ptr, size) os_mem_realloc(ptr, size)
#define IOTA_FREE(ptr) os_mem_free(ptr)
#elif __QCOM_IOTA_PLATFORM
#include <qcom/qcom_mem.h>
#include "platform/qc4010/system/alloc.h"
#define IOTA_ALLOC(size) qcom_mem_alloc(size)
#define IOTA_REALLOC(ptr, size) iota_mem_realloc(ptr, size)
#define IOTA_FREE(ptr) qcom_mem_free(ptr)
#else
#include <stdlib.h>
#define IOTA_ALLOC(size) malloc(size)
#define IOTA_REALLOC(ptr, size) realloc(ptr, size)
#define IOTA_FREE(ptr) free(ptr)
#endif

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_ALLOC_H_
