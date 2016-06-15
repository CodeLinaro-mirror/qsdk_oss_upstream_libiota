// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_MW_COMPAT_H_
#define LIBIOTA_PLATFORM_MW_COMPAT_H_

#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MWSDK_API_VERSION == 33
#include <app_framework.h>
psm_hnd_t sys_psm_get_handle(void);
#endif

#if MWSDK_API_VERSION == 34
#include <psm-utils.h>
#endif

int mw_iota_psm_cli_init(psm_hnd_t hnd, const char* part_name);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_MW_COMPAT_H_
