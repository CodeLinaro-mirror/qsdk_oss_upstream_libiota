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

#ifndef LIBIOTA_PLATFORM_QC_LOG_H_
#define LIBIOTA_PLATFORM_QC_LOG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "qcom/base.h"
#include "threadx/tx_api.h"

/*
* Extracts the file name from a full path name.
*/
const char* qc_iota_extract_file_name(const char* source_path);

#define QC_IOTA_LOG(format_, ...)                    \
  A_PRINTF("[%d %s:%d] " format_ "\n",               \
           (tx_time_get() * 1000) / XT_TICK_PER_SEC, \
           qc_iota_extract_file_name(__FILE__), __LINE__, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_QC_LOG_H_
