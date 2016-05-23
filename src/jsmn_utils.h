// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_ENCODING_JSON_JSMN_UTILS_H_
#define LIBIOTA_SRC_ENCODING_JSON_JSMN_UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "third_party/jsmn/jsmn.h"
#include "iota/const_buffer.h"
#include "iota/status.h"

bool iota_json_strcmp(const IotaConstBuffer* json,
                      const jsmntok_t* tok,
                      const char* str);

/**
 * Makes a copy of the JSON string at token and unescapes the string in the
 * process.
 */
IotaStatus iota_json_copy_and_unescape(const IotaConstBuffer* json,
                                       const jsmntok_t* token,
                                       char* dst,
                                       size_t dst_len);

void print_token_value_(const char* json_bytes, const jsmntok_t* token);

/**
 * Writes a printable version of the index json token the buffer.
 * Returns the address of the supplied buffer.
 */
const char* token_to_string(char* buffer,
                            size_t buffer_size,
                            const char* json,
                            const jsmntok_t* token);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_ENCODING_JSON_JSMN_UTILS_H_
