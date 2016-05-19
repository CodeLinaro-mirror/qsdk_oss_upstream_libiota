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
  IotaTimeProvider* provider = mw_iota_time_provider_create();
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

  int64_t ticks_ms = provider->get_ticks_ms(provider);

  wmlog(logger, "tick1 %lu tick2: %lu time1: %lu ticks_ms: %" PRIu64, tick1,
        tick2, time1, ticks_ms);

  // Test destroy
  mw_iota_time_provider_destroy(provider);
  return true;
}
