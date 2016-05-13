// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_STATE_VERSION_H_
#define LIBIOTA_INCLUDE_IOTA_STATE_VERSION_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <limits.h>
#include <stdint.h>
#include <stdbool.h>

/** Tracks changes to, e.g., trait state. */
typedef uint32_t IotaStateVersion;

/**
 * Returns true if a <= b, subject to integer overflow for a monotonic counter.
 * Will flip after half of the type passes.
 *
 * This implies unchanged traits will be re-transmitted once every 2 billion
 * changes.
 */
static inline bool is_iota_state_version_before_equal(IotaStateVersion a,
                                                      IotaStateVersion b) {
  int32_t delta = b - a;
  return delta >= 0 || delta < INT_MIN;
}

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_STATE_VERSION_H_
