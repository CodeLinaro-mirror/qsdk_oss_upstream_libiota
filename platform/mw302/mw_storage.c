// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <stdlib.h>

#include "platform/mw302/mw_storage.h"

#include "iota/alloc.h"
#include "src/iota_assert.h"
#include "src/log.h"

static const char kMwStorageProviderSettingsFileName[] = {"settings"};
static const char kMwStorageProviderKeysFileName[] = {"name_keys"};
static const char kMwStorageProviderCountersFileName[] = {"counters"};

typedef struct {
  IotaStorageProvider iota_provider;
  const char* dir_name;
} MwStorageProvider;

IotaStatus mw_iota_storage_get_(IotaStorageProvider* provider,
                                IotaStorageFileName name,
                                uint8_t buf[],
                                size_t buf_len,
                                size_t* result_len) {
  IotaStatus return_result = kIotaStatusSuccess;
  return return_result;
}

IotaStatus mw_iota_storage_put_(IotaStorageProvider* provider,
                                IotaStorageFileName name,
                                uint8_t buf[],
                                size_t buf_len) {
  IotaStatus return_result = kIotaStatusSuccess;
  return return_result;
}

IotaStatus mw_iota_storage_clear_(IotaStorageProvider* provider) {
  return kIotaStatusSuccess;
}

IotaStorageProvider* mw_iota_storage_provider_create(const char* root_dir) {
  MwStorageProvider* provider =
      (MwStorageProvider*)IOTA_ALLOC(sizeof(MwStorageProvider));

  if ((provider == NULL)) {
    return NULL;
  }

  *provider = (MwStorageProvider){
      .iota_provider = (IotaStorageProvider){.put = &mw_iota_storage_put_,
                                             .get = &mw_iota_storage_get_,
                                             .clear = &mw_iota_storage_clear_},
      .dir_name = root_dir,
  };

  return (IotaStorageProvider*)provider;
}

void mw_iota_storage_provider_destroy(IotaStorageProvider* storage_provider) {
  IOTA_FREE(storage_provider);
}
