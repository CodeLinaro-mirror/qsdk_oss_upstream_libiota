// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/http_util.h"

#include <string.h>

bool iota_http_form_encode(IotaHttpFormValue form[],
                           size_t form_count,
                           IotaBuffer* result) {
  for (size_t i = 0; i < form_count; ++i) {
    if ((i > 0) && !iota_buffer_append_byte(result, '&')) {
      return false;
    }
    // TODO(jmccullough): STOPSHIP uri escape the values.
    if (!iota_buffer_append(result, (const uint8_t*)form[i].name,
                            strlen(form[i].name)) ||
        !iota_buffer_append_byte(result, '=') ||
        !iota_buffer_append(result, (const uint8_t*)form[i].value,
                            strlen(form[i].value))) {
      return false;
    }
  }
  return true;
}
