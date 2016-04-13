// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/device.h"

#include <stdlib.h>

IotaDevice* iota_device_create(IotaProviders providers) {
  IotaDevice* device = (IotaDevice*)malloc(sizeof(IotaDevice));
  *device = (IotaDevice){
      .providers = providers,
  };
  return device;
}

static void providers_destroy_(IotaProviders* providers) {
  if (providers->httpc != NULL) {
    IotaHttpClientDestroy destroy = providers->httpc->destroy;
    if (destroy != NULL) {
      destroy(providers->httpc);
      providers->httpc = NULL;
    }
  }
}

void iota_device_destroy(IotaDevice* device) {
  providers_destroy_(&device->providers);
  free(device);
}
