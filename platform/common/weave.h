// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/buffer.h"
#include "iota/device.h"
#include "iota/settings.h"

bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_H_
