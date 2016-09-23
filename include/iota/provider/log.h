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

#ifndef LIBIOTA_INCLUDE_IOTA_PROVIDER_LOG_H_
#define LIBIOTA_INCLUDE_IOTA_PROVIDER_LOG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include "iota/provider/time.h"

/**
 * Prints variable argument list based on format.
 * Returns the number of printed characters.
 */
typedef int (*IotaLog)(const char* format, va_list args);

void iota_set_log_function(IotaLog log);

void iota_set_log_time_provider(IotaTimeProvider* provider);

IotaTimeProvider* iota_get_log_time_provider(void);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_LOG_H_
