// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_CLOUD_WEAVE_ENCODING_H_
#define LIBIOTA_SRC_CLOUD_WEAVE_ENCODING_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/cloud/weave.h"

/**
 * Helper struct to carry state to all encoding schemes.
 *
 * Must live past the encode call on the returned IotaJsonValue.
 */
typedef struct {
  const IotaWeaveCloud* cloud;
  IotaStateVersion since;
  bool partial;
} IotaWeaveEncoderContext;

/** Returns an IotaJsonValue to callback-encode the full device definition data.
 */
IotaJsonValue iota_weave_cloud_device_definition_value_(
    const IotaWeaveEncoderContext* context);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_CLOUD_WEAVE_ENCODING_H_
