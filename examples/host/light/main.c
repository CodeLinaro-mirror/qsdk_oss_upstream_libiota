// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "examples/host/provider/curl_httpc.h"
#include "iota/device.h"
#include "src/log.h"

int main(int argc, const char** argv) {
  IOTA_LOG_INFO("Starting light example.\n");

  IotaDevice* device =
      iota_device_create((IotaProviders){.httpc = curl_iota_httpc_create()});

  iota_device_destroy(device);

  return 0;
}
