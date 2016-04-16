// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef IOTA_PLATFORM_POSIX_STORAGE_H_
#define IOTA_PLATFORM_POSIX_STORAGE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/storage.h"

/**
 * Creates an instance of posix storage provider.The parent of
 * the root_dir must exist and the current process should have
 * permission to create directories and files there. Returns
 * NULL if memory allocation fails or root directory creation
 * fails.
 */
IotaStorageProvider* posix_iota_storage_provider_create(const char* root_dir);

// Should be called only after calling create to release resources.
void posix_iota_storage_provider_destroy(IotaStorageProvider* storage_provider);

#ifdef __cplusplus
}
#endif

#endif  // IOTA_PLATFORM_POSIX_STORAGE_H_
