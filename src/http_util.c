// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/http_util.h"

#include <string.h>

#include "src/log.h"

IotaHttpFormValue iota_http_form_buffer_value(
    const char* name,
    const IotaConstBuffer* const_buffer) {
  const uint8_t* bytes = NULL;
  size_t len = 0;

  iota_const_buffer_get_bytes(const_buffer, &bytes, &len);

  return (IotaHttpFormValue){
      .name = name, .value = (const char*)bytes, .value_len = len};
}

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
                            form[i].value_len)) {
      return false;
    }
  }
  return true;
}

IotaStatus iota_http_build_url(const char** url_parts,
                               size_t url_parts_len,
                               IotaHttpFormValue* url_params,
                               size_t url_param_count,
                               IotaBuffer* url_buf) {
  for (size_t i = 0; i < url_parts_len; ++i) {
    if ((i > 0) && !iota_buffer_append_byte(url_buf, '/')) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
    if (!iota_buffer_append(url_buf, (const uint8_t*)url_parts[i],
                            strlen(url_parts[i]))) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
  }

  if (url_params != NULL && url_param_count > 0) {
    if (!iota_buffer_append_byte(url_buf, '?')) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
    if (!iota_http_form_encode(url_params, url_param_count, url_buf)) {
      IOTA_LOG_ERROR("URL too long: %s\n", (const char*)url_buf->bytes);
      return kIotaStatusHttpUrlTooLong;
    }
  }
  return kIotaStatusSuccess;
}

void iota_http_backoff_state_set_success(IotaHttpBackoffState* state) {
  *state = (IotaHttpBackoffState){};
}

void iota_http_backoff_state_add_failure(IotaHttpBackoffState* state,
                                         IotaTimeProvider* time_provider) {
  uint32_t exponent = ++state->failure_count - 1;

  // Max of 32 seconds.
  if (exponent > 5) {
    exponent = 5;
  }

  // TODO(jmccullough): Randomization.
  uint32_t delta = 1 << exponent;

  state->next_retry_ticks = time_provider->get_ticks(time_provider) + delta;
}
