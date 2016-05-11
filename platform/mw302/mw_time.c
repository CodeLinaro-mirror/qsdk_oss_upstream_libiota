// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_time.h"

#include <wmtime.h>
#include <wm_os.h>
#include <wmlog.h>
#include <stdlib.h>

#include "iota/alloc.h"

// TODO(borthakur): Move this to logger provider
static const char* logger = "libiota";

typedef struct { IotaTimeProvider iota_provider; } MwTimeProvider;

time_t mw_iota_time_get_(IotaTimeProvider* provider) {
  return wmtime_time_get_posix();
}

time_t mw_iota_time_get_ticks_(IotaTimeProvider* provider) {
  return os_total_ticks_get() / configTICK_RATE_HZ;
}

uint32_t mw_iota_time_get_accuracy_bound_(IotaTimeProvider* provider) {
  return (1e6) / configTICK_RATE_HZ;
}

IotaTimeProvider* mw_iota_time_provider_create() {
  MwTimeProvider* provider =
      (MwTimeProvider*)IOTA_ALLOC(sizeof(MwTimeProvider));

  if (provider == NULL) {
    wmlog_e(logger, "Provider allocation Failure");
    return NULL;
  }

  *provider = (MwTimeProvider){
      .iota_provider =
          (IotaTimeProvider){
              .get = &mw_iota_time_get_,
              .get_ticks = &mw_iota_time_get_ticks_,
              .get_accuracy_bound = &mw_iota_time_get_accuracy_bound_,
          },
  };

  return (IotaTimeProvider*)provider;
}

void mw_iota_time_provider_destroy(IotaTimeProvider* time_provider) {
  IOTA_FREE(time_provider);
}
