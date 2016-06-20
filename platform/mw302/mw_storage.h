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

#ifndef LIBIOTA_PLATFORM_MW_STORAGE_H_
#define LIBIOTA_PLATFORM_MW_STORAGE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/storage.h"
#include <psm-v2.h>

/**
 *  Creates an instance of mw storage provider. The input
 *  psm_handle should be an initialized persistent storgage
 *  handle.
 */
IotaStorageProvider* mw_iota_storage_provider_create(psm_hnd_t psm_handle);

/**
 *  Destroys the result of mw_iota_storage_provider_create().
 */
void mw_iota_storage_provider_destroy(IotaStorageProvider* storage_provider);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_MW_STORAGE_H_
