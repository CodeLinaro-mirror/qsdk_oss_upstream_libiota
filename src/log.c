// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <iota/provider/log.h>

#include "src/log.h"

IotaLog g_iota_log = &vprintf;

/**
 * Helper to convert from vararg signature to vprintf.
 */
void call_vprintf_(const char* format, ...) IOTA_PRINTFLIKE(1, 2);
void call_vprintf_(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  if (g_iota_log) {
    g_iota_log(format, ap);
  }
  va_end(ap);
}

void iota_log_append_(const char* source_path,
                      int line,
                      int level,
                      const char* format,
                      ...) {
  const char* basename = strrchr(source_path, '/');
  if (basename != NULL) {
    basename = basename + sizeof(char);
  } else {
    basename = source_path;
  }

  char level_name;
  switch (level) {
    case IOTA_LOG_LEVEL_ERROR:
      level_name = 'E';
      break;

    case IOTA_LOG_LEVEL_WARN:
      level_name = 'W';
      break;

    case IOTA_LOG_LEVEL_INFO:
      level_name = 'I';
      break;

    case IOTA_LOG_LEVEL_DEBUG:
      level_name = 'D';
      break;

    default:
      level_name = 'L';
  }

  call_vprintf_("[%c %s:%i] ", level_name, basename, line);

  va_list ap;
  va_start(ap, format);
  if (g_iota_log) {
    g_iota_log(format, ap);
  }
  va_end(ap);

  call_vprintf_("\r\n");
}

void iota_log_simple_(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  if (g_iota_log) {
    g_iota_log(format, ap);
  }
  va_end(ap);
}

void iota_set_log_function(IotaLog log) {
  g_iota_log = log;
}
