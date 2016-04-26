// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_REGISTER_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_REGISTER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "platform/common/weave.h"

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
 * Extracts the registration ticket from the result_json string.
 *
 * If successful, the registration_ticket references the result_json data.
 */
bool iota_weave_get_registration_results(const IotaConstBuffer* result_json,
                                         IotaConstBuffer* registration_ticket);

/**
 * Populates the url_buffer buffer for a registration finalize based
 * on settings and the device.
 *
 * Requires the oauth2 parameters to be populated in settings.
 */
// TODO(jmccullough): Remove payload_buffer if standardizing the signature
// doesn't help.
bool iota_weave_build_finalize_registration(
    const IotaSettings* settings,
    const IotaDevice* device,
    const IotaConstBuffer* registration_ticket,
    IotaBuffer* url_buffer,
    IotaBuffer* payload_buffer);

/**
 * Extracts the authorization code from the result_json string.
 *
 * If successful, the auth_code and device_id references the result_json data.
 */
bool iota_weave_get_finalize_results(const IotaConstBuffer* result_json,
                                     IotaConstBuffer* auth_code,
                                     IotaConstBuffer* device_id);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_REGISTER_H_
