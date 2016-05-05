// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_time.h"

#include <wmstdio.h>
#include <wmlog.h>
#include <wm_os.h>
#include <inttypes.h>

static const char* logger = "libiota_time_test";

bool time_test(void) {
  // Test Create
  IotaTimeProvider* provider = iota_mw_time_provider_create();
  if (provider == NULL) {
    wmlog_e(logger, "Failed to allocate time provider\r\n");
    return false;
  }

  // Test get tick
  time_t tick1 = provider->get_ticks(provider);
  time_t tick2 = provider->get_ticks(provider);
  if (tick2 < tick1) {
    wmlog_e(logger, "Ticks moving back in time.");
    return false;
  }

  // Test get time
  time_t time1 = provider->get(provider);

  // Test accuracy bound
  uint32_t bound = provider->get_accuracy_bound(provider);

  wmlog(logger, "tick1 %lu tick2: %lu time1: %lu bound: %" PRId32, tick1, tick2,
        time1, bound);

  // Test destroy
  iota_mw_time_provider_destroy(provider);
  return true;
}
