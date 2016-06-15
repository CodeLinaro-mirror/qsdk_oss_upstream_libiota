// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_compat.h"

#include <psm.h>

#if MWSDK_API_VERSION == 33
psm_hnd_t sys_psm_get_handle(void) {
  return app_psm_hnd;
}
int mw_iota_psm_cli_init(psm_hnd_t hnd, const char* part_name) {
  return psm_cli_init();
}
#endif

#if MWSDK_API_VERSION == 34
int mw_iota_psm_cli_init(psm_hnd_t hnd, const char* part_name) {
  return psm_cli_init(hnd, part_name);
}
#endif
