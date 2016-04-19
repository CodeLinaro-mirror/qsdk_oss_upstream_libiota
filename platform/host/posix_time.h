// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef IOTA_PLATFORM_POSIX_TIME_H_
#define IOTA_PLATFORM_POSIX_TIME_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/time.h"

/** Creates a posix-backed time provider. */
IotaTimeProvider* posix_iota_time_provider_create();

/** Destroys the result of posix_iota_time_provider_create(). */
void posix_iota_time_provider_destroy(IotaTimeProvider* storage_provider);

#ifdef __cplusplus
}
#endif

#endif  // IOTA_PLATFORM_POSIX_TIME_H_
