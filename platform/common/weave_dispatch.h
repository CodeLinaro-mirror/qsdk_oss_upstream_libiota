// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_DISPATCH_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_DISPATCH_H_

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/device.h"
#include "iota/status.h"
#include "platform/common/weave_command.h"

#ifdef __cplusplus
extern "C" {
#endif

IotaStatus iota_weave_dispatch(IotaDevice* device,
                               const IotaConstBuffer* command_json,
                               IotaWeaveCommand* command);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_DISPATCH_H_
