// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/qc4010/qc_time.h"

#include "iota/alloc.h"
#include "platform/qc4010/qc_log.h"

typedef struct { IotaTimeProvider iota_provider; } QcTimeProvider;

time_t qc_iota_time_get_(IotaTimeProvider* provider) {
  return 10;
}

time_t qc_iota_time_get_ticks_(IotaTimeProvider* provider) {
  return 20;
}

int64_t qc_iota_time_get_ticks_ms_(IotaTimeProvider* provider) {
  return 30;
}

IotaTimeProvider* qc_iota_time_provider_create() {
  QcTimeProvider* provider =
      (QcTimeProvider*)IOTA_ALLOC(sizeof(QcTimeProvider));

  if (provider == NULL) {
    QC_IOTA_LOG("Provider allocation Failure");
    return NULL;
  }

  *provider = (QcTimeProvider){
      .iota_provider =
          (IotaTimeProvider){
              .get = &qc_iota_time_get_,
              .get_ticks = &qc_iota_time_get_ticks_,
              .get_ticks_ms = &qc_iota_time_get_ticks_ms_,
          },
  };

  return (IotaTimeProvider*)provider;
}

void qc_iota_time_provider_destroy(IotaTimeProvider* time_provider) {
  IOTA_FREE(time_provider);
}
