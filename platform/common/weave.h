// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/device.h"
#include "iota/settings.h"

/**
 * Populates the url_buffer and payload buffer for a registration ticket based
 * on settings and the device.
 *
 * Requires the oauth2 parameters to be populated in settings.
 */
bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer);

/**
 * Populates the url_buffer buffer for a registration finalize based
 * on settings and the device.
 *
 * Requires the oauth2 parameters to be populated in settings.
 */
// TODO(jmccullough): Remove payload_buffer if standardizing the signature
// doesn't help.
bool iota_weave_build_finalize_registration(const IotaSettings* settings,
                                            const IotaDevice* device,
                                            const char* registration_ticket,
                                            IotaBuffer* url_buffer,
                                            IotaBuffer* payload_buffer);

/**
 * Extracts the authorization code from the result_json string.
 */
bool iota_weave_get_finalize_results(const IotaConstBuffer* result_json,
                                     IotaConstBuffer* auth_code);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_H_
