// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/json_encoder.h"

struct IotaJsonObjectCallbackContext_ {
  IotaBuffer* buffer;
  bool need_comma;
};

IotaJsonValue iota_json_string_with_length(const char* string, size_t len) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeString, .count = len, .string = string};
}

IotaJsonValue iota_json_object_callback(IotaJsonObjectCallback callback,
                                        void* data) {
  return (IotaJsonValue){.type = kIotaJsonTypeObjectCallback,
                         .object_callback.callback = callback,
                         .object_callback.data = data};
}

static bool string_to_buf_(const char* str, size_t len, IotaBuffer* buffer) {
  // TODO(jmccullough): STOPSHIP escape string.
  return iota_buffer_append_byte(buffer, '"') &&
         iota_buffer_append(buffer, (const uint8_t*)str, len) &&
         iota_buffer_append_byte(buffer, '"');
}

static bool pair_to_buf_(const IotaJsonObjectPair* pair, IotaBuffer* buffer) {
  return (string_to_buf_(pair->key, pair->key_len, buffer) &&
          iota_buffer_append_byte(buffer, ':') &&
          iota_json_encode_value(&pair->value, buffer));
}

static bool encode_object_callback_(IotaJsonObjectCallback callback,
                                    void* data,
                                    IotaBuffer* buffer) {
  IotaJsonObjectCallbackContext context = {.buffer = buffer,
                                           .need_comma = false};
  return iota_buffer_append_byte(buffer, '{') && callback(&context, data) &&
         iota_buffer_append_byte(buffer, '}');
}

bool iota_json_encode_value(const IotaJsonValue* value, IotaBuffer* buffer) {
  switch (value->type) {
    case kIotaJsonTypeString: {
      return string_to_buf_(value->string, value->count, buffer);
    }
    case kIotaJsonTypeObject: {
      return iota_json_encode_object(&value->object, buffer);
    }
    case kIotaJsonTypeObjectCallback: {
      return encode_object_callback_(value->object_callback.callback,
                                     value->object_callback.data, buffer);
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
    if (!pair_to_buf_(&object->values[i], buffer)) {
      return false;
    }
  }

  return iota_buffer_append_byte(buffer, '}');
}

bool iota_json_object_callback_append(IotaJsonObjectCallbackContext* context,
                                      IotaJsonObjectPair* pair) {
  if (context->need_comma && !iota_buffer_append_byte(context->buffer, ',')) {
    return false;
  }
  if (!pair_to_buf_(pair, context->buffer)) {
    return false;
  }
  context->need_comma = true;
  return true;
}
