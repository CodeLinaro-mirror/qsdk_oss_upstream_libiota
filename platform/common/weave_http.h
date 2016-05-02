// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_HTTP_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_HTTP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/http_util.h"
#include "platform/common/weave.h"

/** Helper functions for preparing http requests. */

IotaStatus iota_weave_cloud_send_get_with_oauth_(
    IotaWeaveCloud* cloud,
    const char** url_parts,
    size_t url_parts_len,
    IotaHttpFormValue* get_params,
    size_t get_param_count,
    IotaHttpClientResponseCallback callback);

IotaStatus iota_weave_cloud_send_patch_with_oauth_(
    IotaWeaveCloud* cloud,
    const char** url_parts,
    size_t url_parts_len,
    IotaBuffer* data_buffer,
    IotaHttpClientResponseCallback callback);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_HTTP_H_
