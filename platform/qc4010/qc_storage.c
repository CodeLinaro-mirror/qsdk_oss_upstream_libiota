// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/qc4010/qc_storage.h"

#include "iota/alloc.h"
#include "platform/qc4010/qc_log.h"

typedef struct { IotaStorageProvider iota_provider; } QcStorageProvider;

IotaStatus qc_iota_storage_get_(IotaStorageProvider* provider,
                                IotaStorageFileName name,
                                uint8_t buf[],
                                size_t buf_len,
                                size_t* result_len) {
  return kIotaStatusStorageError;
}

IotaStatus qc_iota_storage_put_(IotaStorageProvider* provider,
                                IotaStorageFileName name,
                                const uint8_t buf[],
                                size_t buf_len) {
  return kIotaStatusSuccess;
}

IotaStatus qc_iota_storage_clear_(IotaStorageProvider* provider) {
  return kIotaStatusSuccess;
}

IotaStorageProvider* qc_iota_storage_provider_create() {
  QcStorageProvider* provider =
      (QcStorageProvider*)IOTA_ALLOC(sizeof(QcStorageProvider));

  if ((provider == NULL)) {
    QC_IOTA_LOG("Provider allocation failed");
    return NULL;
  }

  *provider = (QcStorageProvider){
      .iota_provider = (IotaStorageProvider){.put = &qc_iota_storage_put_,
                                             .get = &qc_iota_storage_get_,
                                             .clear = &qc_iota_storage_clear_},
  };

  return (IotaStorageProvider*)provider;
}

void qc_iota_storage_provider_destroy(IotaStorageProvider* storage_provider) {
  IOTA_FREE(storage_provider);
}
