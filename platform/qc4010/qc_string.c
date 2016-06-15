// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base.h"
#include "qcom_utils.h"

char* strrchr(const char* str, int c) {
  char* ret = 0;
  do {
    if (*str == (char)c) {
      ret = (char*)str;
    }
  } while (*str++);
  return ret;
}

size_t strnlen(const char* s, size_t maxlen) {
  size_t len = 0;
  for (const char *iter = s; *iter && (len < maxlen); ++iter, ++len) {
  }

  return len;
}

float strtof(const char* nptr, char** endptr) {
  return 1.0;
}

long long int strtoll(const char* nptr, char** endptr, int base) {
  return 1L;
}
