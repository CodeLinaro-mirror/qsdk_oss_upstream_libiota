// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_JSON_ENCODER_H_
#define LIBIOTA_SRC_JSON_ENCODER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "iota/buffer.h"

typedef struct IotaJsonValue_ IotaJsonValue;
typedef struct IotaJsonObject_ IotaJsonObject;
typedef struct IotaJsonObjectPair_ IotaJsonObjectPair;

typedef enum {
  kIotaJsonTypeUnknown = 0,
  kIotaJsonTypeString = 1,
  kIotaJsonTypeObject = 2,
} IotaJsonType;

struct IotaJsonObject_ {
  size_t count;
  const IotaJsonObjectPair* values;
};

struct IotaJsonValue_ {
  IotaJsonType type;
  size_t count;
  union {
    const char* string;
    IotaJsonObject object;
  };
};

struct IotaJsonObjectPair_ {
  size_t key_len;
  const char* key;
  IotaJsonValue value;
};

/** Creates a string value with an explicit length */
IotaJsonValue iota_json_string_with_length(const char* string, size_t len);

/** Creates a string value. */
static inline IotaJsonValue iota_json_string(const char* string) {
  return iota_json_string_with_length(string, strlen(string));
}

/** Returns a key value dict object with an explicit key length. */
static inline IotaJsonObjectPair iota_json_object_pair_with_length(
    const char* key,
    size_t len,
    IotaJsonValue value) {
  return (IotaJsonObjectPair){.key_len = len, .key = key, .value = value};
}

/** Returns a key value dict object. */
static inline IotaJsonObjectPair iota_json_object_pair(const char* key,
                                                       IotaJsonValue value) {
  return iota_json_object_pair_with_length(key, strlen(key), value);
}

/** Returns a JsonObject with the array of key-value pairs. */
static inline IotaJsonObject iota_json_object(const IotaJsonObjectPair* values,
                                              size_t count) {
  return (IotaJsonObject){.count = count, .values = values};
}

/** Helper to count the number of key-value pairs in an inline array. */
static inline size_t iota_json_object_pair_count(size_t size) {
  return size / sizeof(IotaJsonObjectPair);
}

/** Encodes a value to the provided buffer. */
bool iota_json_encode_value(const IotaJsonValue* value, IotaBuffer* buffer);

/** Encodes an object to the provided buffer. */
bool iota_json_encode_object(const IotaJsonObject* object, IotaBuffer* buffer);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_JSON_ENCODER_H_
