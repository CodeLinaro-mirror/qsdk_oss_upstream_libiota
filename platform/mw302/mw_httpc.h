// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_MW_HTTPC_H_
#define LIBIOTA_PLATFORM_MW_HTTPC_H_

#include "iota/provider/httpc.h"

IotaHttpClientProvider* mw_iota_httpc_create();

void mw_iota_httpc_run_once(IotaHttpClientProvider* provider, int wait_ms);

#endif  // LIBIOTA_PLATFORM_MW_HTTPC_H_
