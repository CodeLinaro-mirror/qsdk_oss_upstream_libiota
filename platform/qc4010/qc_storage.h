// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_QC_STORAGE_H_
#define LIBIOTA_PLATFORM_QC_STORAGE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/storage.h"

/**
 *  Creates an instance of qc storage provider. The input
 *  psm_handle should be an initialized persistent storgage
 *  handle.
 */
IotaStorageProvider* qc_iota_storage_provider_create();

/**
 *  Destroys the result of qc_iota_storage_provider_create().
 */
void qc_iota_storage_provider_destroy(IotaStorageProvider* storage_provider);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_QC_STORAGE_H_
