// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <stdio.h>
#include <stdarg.h>
#include "base.h"
#include "qcom_utils.h"

#define QCOM_IOTA_MAX_MSG_LEN 128
static char log_msg_buf_[QCOM_IOTA_MAX_MSG_LEN];

int vprintf(const char* format, va_list args) {
  qcom_vsnprintf(log_msg_buf_, sizeof(log_msg_buf_), format, args);
  return A_PRINTF("%s", log_msg_buf_);
}

int vsnprintf(char* str, size_t size, const char* format, va_list args) {
  return qcom_vsnprintf(str, size, format, args);
}
