// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/const_buffer.h"
#include "src/iota_assert.h"

IotaConstBuffer iota_const_buffer(const uint8_t* bytes, size_t length) {
  if (bytes == NULL) {
    IOTA_ASSERT(length == 0, "Expected NULL const_buffer to have length 0\n");
  }

  return (IotaConstBuffer){
    .bytes = bytes,
    .length = length
  };
}

IotaConstBuffer iota_const_buffer_from_buffer(IotaBuffer* buffer) {
  return iota_const_buffer(buffer->bytes, buffer->length);
}

void iota_const_buffer_init(IotaConstBuffer* const_buffer,
                            const uint8_t* bytes,
                            size_t length) {
  *const_buffer = iota_const_buffer(bytes, length);
}

void iota_const_buffer_init_from_buffer(IotaConstBuffer* const_buffer,
                                        IotaBuffer* buffer) {
  *const_buffer = iota_const_buffer_from_buffer(buffer);
}

bool iota_const_buffer_is_null(IotaConstBuffer* const_buffer) {
  return const_buffer->bytes == NULL;
}

void iota_const_buffer_get_bytes(IotaConstBuffer* const_buffer,
                                 const uint8_t** bytes,
                                 size_t* length) {
  *bytes = const_buffer->bytes;
  *length = const_buffer->length;
}
