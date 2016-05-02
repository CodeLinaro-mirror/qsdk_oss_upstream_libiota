// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_ENCODING_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_ENCODING_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "platform/common/weave.h"

/** Returns an IotaJsonValue to callback-encode the device draft data. */
IotaJsonValue iota_weave_cloud_device_draft_value_(const IotaDevice* device);

/** Returns an IotaJsonValue to callback-encode the full device state. */
IotaJsonValue iota_weave_cloud_device_full_state_value_(
    const IotaDevice* device);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_ENCODING_H_
