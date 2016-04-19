// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_HTTP_UTIL_H_
#define LIBIOTA_INCLUDE_IOTA_HTTP_UTIL_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"

typedef struct {
  const char* name;
  const char* value;
  size_t value_len;
} IotaHttpFormValue;

static inline size_t iota_http_form_value_count(size_t size) {
  return size / sizeof(IotaHttpFormValue);
}

static inline IotaHttpFormValue iota_http_form_value(const char* name,
                                                     const char* value) {
  return (IotaHttpFormValue){
      .name = name, .value = value, .value_len = strlen(value)};
}

IotaHttpFormValue iota_http_form_buffer_value(
    const char* name,
    const IotaConstBuffer* const_buffer);

bool iota_http_form_encode(IotaHttpFormValue form[],
                           size_t form_count,
                           IotaBuffer* result);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_HTTP_UTIL_H_
