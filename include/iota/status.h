// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_STATUS_H_
#define LIBIOTA_INCLUDE_IOTA_STATUS_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  kIotaStatusSuccess = 0
} IotaStatus;

static inline bool iota_status_is_success(IotaStatus status) {
  return status == kIotaStatusSuccess;
}

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_STATUS_H_
