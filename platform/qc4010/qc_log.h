// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_QC_LOG_H_
#define LIBIOTA_PLATFORM_QC_LOG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "qcom/base.h"

#define QC_IOTA_LOG(format_, ...) \
  A_PRINTF("[%s:%d] " format_ "\n", __FILE__, __LINE__, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_QC_LOG_H_
