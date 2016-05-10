// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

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
