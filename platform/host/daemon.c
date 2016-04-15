// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/daemon.h"

#include <stdlib.h>

#include "iota/device.h"
#include "iota/settings.h"

struct IotaDaemon_ {
  IotaDevice* device;
  IotaSettings settings;
};

IotaDaemon* iota_daemon_create(IotaTrait** traits, size_t trait_count) {
  IotaDaemon* daemon = (IotaDaemon*)malloc(sizeof(IotaDaemon));
  *daemon = (IotaDaemon){.device = iota_device_create(traits, trait_count)};
  // TODO(jmccullough): Read settings from somewhere.
  return daemon;
}

void iota_daemon_run(IotaDaemon* daemon) {}

void iota_daemon_destroy(IotaDaemon* daemon) {
  if (daemon == NULL) {
    return;
  }

  iota_device_destroy(daemon->device);

  free(daemon);
}
