// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/json_encoder.h"

#include "src/log.h"

struct IotaJsonArrayCallbackContext_ {
  IotaBuffer* buffer;
  bool need_comma;
};

struct IotaJsonObjectCallbackContext_ {
  IotaBuffer* buffer;
  bool need_comma;
};

IotaJsonValue iota_json_boolean(bool bool_value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeBoolean, .boolean = bool_value,
  };
}

IotaJsonValue iota_json_string_with_length(const char* string, size_t len) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeString, .count = len, .string = string,
  };
}

IotaJsonValue iota_json_raw_with_length(const char* raw_json, size_t len) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeRaw, .count = len, .raw_json = raw_json};
}

IotaJsonValue iota_json_array(IotaJsonValue values[], size_t count) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeArray, .count = count, .array = values,
  };
}

IotaJsonValue iota_json_array_callback(IotaJsonArrayCallback callback,
                                       const void* data) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeArrayCallback,
      .array_callback.callback = callback,
      .array_callback.data = data,
  };
}

IotaJsonValue iota_json_object_callback(IotaJsonObjectCallback callback,
                                        const void* data) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeObjectCallback,
      .object_callback.callback = callback,
      .object_callback.data = data,
  };
}

static bool boolean_to_buf_(bool b, IotaBuffer* buffer) {
  const char* json_bool_value = b ? "true" : "false";
  return iota_buffer_append(buffer, (const uint8_t*)json_bool_value,
                            strlen(json_bool_value));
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

static bool encode_array_callback_(IotaJsonArrayCallback callback,
                                   const void* data,
                                   IotaBuffer* buffer) {
  IotaJsonArrayCallbackContext context = {.buffer = buffer,
                                          .need_comma = false};
  return iota_buffer_append_byte(buffer, '[') && callback(&context, data) &&
         iota_buffer_append_byte(buffer, ']');
}

static bool encode_object_callback_(IotaJsonObjectCallback callback,
                                    const void* data,
                                    IotaBuffer* buffer) {
  IotaJsonObjectCallbackContext context = {.buffer = buffer,
                                           .need_comma = false};
  return iota_buffer_append_byte(buffer, '{') && callback(&context, data) &&
         iota_buffer_append_byte(buffer, '}');
}

static bool encode_array_punt_to_callback_(
    IotaJsonArrayCallbackContext* context,
    const void* data) {
  const IotaJsonValue* value = (IotaJsonValue*)data;

  for (size_t i = 0; i < value->count; ++i) {
    if (!iota_json_array_callback_append(context, &value->array[i])) {
      return false;
    }
  }

  return true;
}

static bool encode_array_(const IotaJsonValue* value, IotaBuffer* buffer) {
  return encode_array_callback_(encode_array_punt_to_callback_,
                                (const void*)value, buffer);
}

static bool encode_raw_(const IotaJsonValue* value, IotaBuffer* buffer) {
  return iota_buffer_append(buffer, (const uint8_t*)value->raw_json,
                            value->count);
}

bool iota_json_encode_value(const IotaJsonValue* value, IotaBuffer* buffer) {
  switch (value->type) {
    case kIotaJsonTypeBoolean: {
      return boolean_to_buf_(value->boolean, buffer);
    }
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
    case kIotaJsonTypeArray: {
      return encode_array_(value, buffer);
    }
    case kIotaJsonTypeArrayCallback: {
      return encode_array_callback_(value->array_callback.callback,
                                    value->array_callback.data, buffer);
    }
    case kIotaJsonTypeRaw: {
      return encode_raw_(value, buffer);
    }
    default: {
      IOTA_LOG_ERROR("Unknown value type: %d\n", value->type);
      break;
    }
  }
  return false;
}

static bool encode_object_punt_to_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  const IotaJsonObject* object = (const IotaJsonObject*)data;

  for (int i = 0; i < object->count; ++i) {
    if (!iota_json_object_callback_append(context, &object->values[i])) {
      return false;
    }
  }
  return true;
}

bool iota_json_encode_object(const IotaJsonObject* object, IotaBuffer* buffer) {
  return encode_object_callback_(encode_object_punt_to_callback_,
                                 (const void*)object, buffer);
}

bool iota_json_array_callback_append(IotaJsonArrayCallbackContext* context,
                                     const IotaJsonValue* value) {
  if (context->need_comma && !iota_buffer_append_byte(context->buffer, ',')) {
    return false;
  }
  if (!iota_json_encode_value(value, context->buffer)) {
    return false;
  }
  context->need_comma = true;
  return true;
}

bool iota_json_object_callback_append(IotaJsonObjectCallbackContext* context,
                                      const IotaJsonObjectPair* pair) {
  if (context->need_comma && !iota_buffer_append_byte(context->buffer, ',')) {
    return false;
  }
  if (!pair_to_buf_(pair, context->buffer)) {
    return false;
  }
  context->need_comma = true;
  return true;
}
