// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/jsmn_utils.h"

#include "iota/status.h"
#include "log.h"
#include "third_party/jsmn/jsmn.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool iota_json_strcmp(const IotaConstBuffer* json,
                      const jsmntok_t* token,
                      const char* str) {
  if (token->type != JSMN_STRING) {
    return false;
  }

  size_t length = token->end - token->start;

  IotaConstBuffer slice = iota_const_buffer_slice(json, token->start, length);
  return iota_const_buffer_strcmp(&slice, str) == 0;
}

IotaStatus iota_json_copy_and_unescape(const IotaConstBuffer* json,
                                       const jsmntok_t* token,
                                       char* dst,
                                       size_t dst_len) {
  IotaConstBuffer sub =
      iota_const_buffer_slice(json, token->start, token->end - token->start);

  // The output string length will be less than or equal to the input length.
  int len = token->end - token->start;
  if (len + 1 > dst_len) {
    return kIotaStatusBufferTooSmall;
  }

  for (int i = 0; i < len; i++) {
    // STOPSHIP(dkhawk): handle more escape sequences
    // Strip escaped quotes
    if (i + 1 < len) {
      if ('\\' == sub.bytes[i] && '"' == sub.bytes[i + 1]) {
        *(dst++) = '"';
        i++;
        continue;
      }
    }
    *(dst++) = sub.bytes[i];
  }

  *dst = '\0';
  return kIotaStatusSuccess;
}

void print_token_value_(const char* json_bytes, const jsmntok_t* token) {
  for (int j = token->start; j < token->end; ++j) {
    char c = json_bytes[j];
    if (isprint((int)c)) {
      putchar(c);
    } else {
      printf("\\x%02x", c);
    }
  }
}

const char* token_to_string(char* buffer,
                            size_t buffer_size,
                            const char* json_bytes,
                            const jsmntok_t* token) {
  size_t i = 0;
  for (int j = token->start; (j < token->end) && (i < (buffer_size - 1)); ++j) {
    char c = json_bytes[j];
    if (isprint((int)c)) {
      buffer[i] = c;
      ++i;
    } else {
      i += snprintf(buffer + i, buffer_size - i, "\\x%02x", c);
    }
  }

  buffer[i] = '\0';
  return buffer;
}
