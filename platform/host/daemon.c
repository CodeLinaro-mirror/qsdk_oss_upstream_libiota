// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/daemon.h"

#include <stdlib.h>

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

IotaDevice* iota_daemon_get_device(IotaDaemon* daemon) {
  return daemon->device;
}

IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon) {
  return &daemon->settings;
}

void iota_daemon_run(IotaDaemon* daemon) {}

void iota_daemon_destroy(IotaDaemon* daemon) {
  if (daemon == NULL) {
    return;
  }

  iota_device_destroy(daemon->device);

  free(daemon);
}
