// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_PROVIDER_STORAGE_H_
#define LIBIOTA_INCLUDE_IOTA_PROVIDER_STORAGE_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>

#include "iota/status.h"

/**
 * The storage provider enables the persistence of settings and cryptographic
 * matter.  It is intended to be simple to implement on MCUs with limited
 * storage support.
 *
 * TODO: A discussion on sizing, maybe some constants (files <4k?).
 */

/**
 * Opaque blob names. Enums, rather than strings, are used to simplify
 * provider implementations.
 */
typedef enum {
  kIotaStorageFileNameSettings = 0,
  kIotaStorageFileNameKeys = 1,
  kIotaStorageFileNameCounters = 2,
  // File ids 3-99 are reserved for future Iota use.  Application developers
  // that would like to share the same name-space can use ids starting at
  // VendorStart.
  kIotaStorageFileNameVendorStart = 100,
} IotaStorageFileName;

typedef struct IotaStorageProvider_ IotaStorageProvider;

typedef bool (*IotaStorageInit)(void);
typedef IotaStatus (*IotaStoragePut)(IotaStorageFileName name, uint8_t buf[], size_t buf_len);
typedef IotaStatus (*IotaStorageGet)(IotaStorageFileName, uint8_t buf[], size_t buf_len, size_t *result_len);
typedef size_t (*IotaStorageSizeAlign)(size_t size);

struct IotaStorageProvider_ {
  /**
  * Initializes any global state for the storage provider at 
  * startup.  No other iota functions may be invoked. 
  */
  IotaStorageInit init;

  /**
  * Writes the provided buffer into a named blob.  If the write
  * fails, due to errors or power failure, subsequent calls to
  * iota_storage_get should return the prior version.
  */
  IotaStoragePut put;

  /**
  * Reads the named blob into the provided buffer and stores the blob length into
  * result_len.  If the size of the actual blob exceeds the buffer, no data is
  * returned.
  */
  IotaStorageGet get; 

  /**
  * Aligns a length to a value that is acceptable to the underlying filesystem.
  */
  IotaStorageSizeAlign align_size;
}; 

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_PROVIDER_STORAGE_H_
