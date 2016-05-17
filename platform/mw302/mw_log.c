// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_log.h"
#include "iota/config.h"

#include <stdio.h>
#include <wmstdio.h>

#if defined(IOTA_LOG_LEVEL) && IOTA_LOG_LEVEL > 0
static char log_msg_buf_[MAX_MSG_LEN];
#endif

int mw_iota_log(const char* format, va_list args) {
#if defined(IOTA_LOG_LEVEL) && IOTA_LOG_LEVEL > 0
  if (vsnprintf(log_msg_buf_, MAX_MSG_LEN, &format[0], args) >= MAX_MSG_LEN) {
    // Message is truncated due to lack of space and therefore a '\n' might have
    // been dropped. Hence change the last two bytes to be printed to
    // <\n. '<' indicates that trucation occurred.
    // Assume here that MAX_MSG_LEN > 3.
    log_msg_buf_[MAX_MSG_LEN - 3] = '>';
    log_msg_buf_[MAX_MSG_LEN - 2] = '\n';
  }
  return wmprintf("%s", log_msg_buf_);
#else
  return -1;
#endif
}
