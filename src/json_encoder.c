// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/json_encoder.h"
#include "src/iota_assert.h"

#include <stdio.h>

// Maximum 24 digit json numbers are supported.
static const int kMaxJsonNumberSize = 24;

// Format specifier for escaping json code points.
static const char kU16EscapeFormat[] = "\\u%04X";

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

IotaJsonValue iota_json_uint16(uint16_t value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeUint16, .uint16 = value,
  };
}

IotaJsonValue iota_json_int16(int16_t value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeInt16, .int16 = value,
  };
}

IotaJsonValue iota_json_uint32(uint32_t value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeUint32, .uint32 = value,
  };
}

IotaJsonValue iota_json_int32(int32_t value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeInt32, .int32 = value,
  };
}
IotaJsonValue iota_json_uint64(uint64_t value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeUint64, .uint64 = value,
  };
}

IotaJsonValue iota_json_int64(int64_t value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeInt64, .int64 = value,
  };
}

IotaJsonValue iota_json_float(float value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeFloat, .float_value = value,
  };
}

IotaJsonValue iota_json_double(double value) {
  return (IotaJsonValue){
      .type = kIotaJsonTypeDouble, .double_value = value,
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

static bool uint16_to_buf_(uint16_t value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%hu", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool int16_to_buf_(int16_t value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%hd", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool uint32_to_buf_(uint32_t value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%u", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool int32_to_buf_(int32_t value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%d", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool uint64_to_buf_(uint64_t value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%lu", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool int64_to_buf_(int64_t value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%ld", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool float_to_buf_(float value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%f", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

static bool double_to_buf_(double value, IotaBuffer* buffer) {
  char json_value[kMaxJsonNumberSize];
  IOTA_ASSERT(snprintf(json_value, kMaxJsonNumberSize, "%lf", value) >= 0,
              "snprintf failed");
  return iota_buffer_append(buffer, (const uint8_t*)json_value,
                            strlen(json_value));
}

bool escape_json_string(const char* str, size_t len, IotaBuffer* buffer) {
  for (unsigned index = 0; index < len; ++index) {
    unsigned current_char = (unsigned char)str[index];
    bool is_special_char = true;
    char* replaced_encoded_char;

    // Check for special json characters.
    switch (current_char) {
      case '"':
        replaced_encoded_char = "\\\"";
        break;
      case '\\':
        replaced_encoded_char = "\\\\";
        break;
      case '\b':
        replaced_encoded_char = "\\b";
        break;
      case '\f':
        replaced_encoded_char = "\\f";
        break;
      case '\n':
        replaced_encoded_char = "\\n";
        break;
      case '\r':
        replaced_encoded_char = "\\r";
        break;
      case '\t':
        replaced_encoded_char = "\\t";
        break;
      default:
        is_special_char = false;
        break;
    }

    if (is_special_char) {
      if (!iota_buffer_append(buffer, (uint8_t*)replaced_encoded_char,
                              strlen(replaced_encoded_char))) {
        return false;
      }
      continue;
    }

    // Check for non printable characters.
    if (current_char <= 0x1F || current_char >= 0x80) {
      char encoded_char[7];  // Space for \uxxxx'\0'.
      IOTA_ASSERT(snprintf(encoded_char, sizeof(encoded_char), kU16EscapeFormat,
                           current_char) >= 0,
                  "snprintf failed");
      if (!iota_buffer_append(buffer, (const uint8_t*)encoded_char,
                              strlen(encoded_char))) {
        return false;
      }
    } else {
      if (!iota_buffer_append_byte(buffer, (uint8_t)current_char)) {
        return false;
      }
    }
  }
  return true;
}

static bool string_to_buf_(const char* str, size_t len, IotaBuffer* buffer) {
  return iota_buffer_append_byte(buffer, '"') &&
         escape_json_string(str, len, buffer) &&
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
    case kIotaJsonTypeUint16: {
      return uint16_to_buf_(value->uint16, buffer);
    }
    case kIotaJsonTypeInt16: {
      return int16_to_buf_(value->int16, buffer);
    }
    case kIotaJsonTypeUint32: {
      return uint32_to_buf_(value->uint32, buffer);
    }
    case kIotaJsonTypeInt32: {
      return int32_to_buf_(value->int32, buffer);
    }
    case kIotaJsonTypeUint64: {
      return uint64_to_buf_(value->uint64, buffer);
    }
    case kIotaJsonTypeInt64: {
      return int64_to_buf_(value->int64, buffer);
    }
    case kIotaJsonTypeFloat: {
      return float_to_buf_(value->float_value, buffer);
    }
    case kIotaJsonTypeDouble: {
      return double_to_buf_(value->double_value, buffer);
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
