// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_CONST_BUFFER_H_
#define LIBIOTA_INCLUDE_IOTA_CONST_BUFFER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/buffer.h"

typedef struct {
  const uint8_t* bytes;
  size_t length;
} IotaConstBuffer;

/**
 * Returns an initialized IotaConstBuffer struct.
 */
IotaConstBuffer iota_const_buffer(const uint8_t* bytes, size_t length);

/**
 * Returns an initialized IotaConstBuffer struct containing the used portion
 * of the given IotaBuffer.
 */
IotaConstBuffer iota_const_buffer_from_buffer(IotaBuffer* buffer);

/**
 * Initializes the given IotaConstBuffer struct.
 */
void iota_const_buffer_init(IotaConstBuffer* const_buffer,
                            const uint8_t* bytes,
                            size_t length);

/**
 * Initializes the given IotaConstBuffer struct to the used portion of the given
 * IotaBuffer.
 */
void iota_const_buffer_init_from_buffer(IotaConstBuffer* const_buffer,
                                        IotaBuffer* buffer);

/**
 * Returns true if the buffer object has no backing bytes.
 */
bool iota_const_buffer_is_null(IotaConstBuffer* const_buffer);

/**
 * Returns the backing storage of this buffer.
 */
void iota_const_buffer_get_bytes(const IotaConstBuffer* const_buffer,
                                 const uint8_t** bytes,
                                 size_t* length);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CONST_BUFFER_H_
