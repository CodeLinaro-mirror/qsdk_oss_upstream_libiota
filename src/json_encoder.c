// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/json_encoder.h"

IotaJsonValue iota_json_string_with_length(const char* string, size_t len) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeString, .count = len, .string = string};
}

static bool string_to_buf_(const char* str, size_t len, IotaBuffer* buffer) {
  // TODO(jmccullough): STOPSHIP escape string.
  return iota_buffer_append_byte(buffer, '"') &&
         iota_buffer_append(buffer, (const uint8_t*)str, len) &&
         iota_buffer_append_byte(buffer, '"');
}

bool iota_json_encode_value(const IotaJsonValue* value, IotaBuffer* buf) {
  switch (value->type) {
    case kIotaJsonTypeString: {
      return string_to_buf_(value->string, value->count, buf);
    }
    case kIotaJsonTypeObject: {
      return iota_json_encode_object(&value->object, buf);
    }
    default:
      return false;
  }
  return false;
}

bool iota_json_encode_object(const IotaJsonObject* object, IotaBuffer* buffer) {
  if (!iota_buffer_append_byte(buffer, '{')) {
    return false;
  }

  for (int i = 0; i < object->count; ++i) {
    if ((i > 0) && !iota_buffer_append_byte(buffer, ',')) {
      return false;
    }
    if (!(string_to_buf_(object->values[i].key, object->values[i].key_len,
                         buffer) &&
          iota_buffer_append_byte(buffer, ':') &&
          iota_json_encode_value(&object->values[i].value, buffer))) {
      return false;
    }
  }

  return iota_buffer_append_byte(buffer, '}');
}
