// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/posix_time.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/sysinfo.h>

#include "src/iota_assert.h"

typedef struct { IotaTimeProvider iota_provider; } PosixTimeProvider;

time_t iota_posix_time_get_(IotaTimeProvider* provider) {
  return time(NULL);
}

time_t iota_posix_time_get_ticks_(IotaTimeProvider* provider) {
  struct timespec tp;
  if (clock_gettime(CLOCK_MONOTONIC, &tp) == 0) {
    return tp.tv_sec;
  }

  return -1;
}

uint32_t iota_posix_time_get_accuracy_bound_(IotaTimeProvider* provider) {
  return 10000;  // Granularity of 10000 microseconds = 10 mseconds.
}

IotaTimeProvider* posix_iota_time_provider_create() {
  PosixTimeProvider* provider =
      (PosixTimeProvider*)malloc(sizeof(PosixTimeProvider));
  IOTA_LOG_WARN("malloced %p\n", provider);
  IOTA_ASSERT(provider != 0, "Allocation failure");

  *provider = (PosixTimeProvider){
      .iota_provider =
          (IotaTimeProvider){
              .get = &iota_posix_time_get_,
              .get_ticks = &iota_posix_time_get_ticks_,
              .get_accuracy_bound = &iota_posix_time_get_accuracy_bound_,
          },
  };

  return (IotaTimeProvider*)provider;
}

void posix_iota_time_provider_destroy(IotaTimeProvider* time_provider) {
  free(time_provider);
}
