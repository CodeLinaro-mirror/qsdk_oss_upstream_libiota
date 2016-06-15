// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_QC_TIME_H_
#define LIBIOTA_PLATFORM_QC_TIME_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/provider/time.h"

/** Creates a qc time provider. */
IotaTimeProvider* qc_iota_time_provider_create();

/** Destroys the result of qc_iota_time_provider_create(). */
void qc_iota_time_provider_destroy(IotaTimeProvider* time_provider);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_QC_TIME_H_
