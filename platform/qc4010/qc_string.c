/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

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
