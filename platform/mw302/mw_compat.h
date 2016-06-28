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

#ifndef LIBIOTA_PLATFORM_MW_COMPAT_H_
#define LIBIOTA_PLATFORM_MW_COMPAT_H_

#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MWSDK_API_VERSION == 33
#include <app_framework.h>
psm_hnd_t sys_psm_get_handle(void);
#endif

#if MWSDK_API_VERSION == 34
#include <psm-utils.h>
#endif

int mw_iota_psm_cli_init(psm_hnd_t hnd, const char* part_name);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_MW_COMPAT_H_
