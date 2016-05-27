// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/daemon.h"

#include "iota/alloc.h"

IotaDevice* iota_daemon_get_device(IotaDaemon* daemon) {
  return daemon->device;
}

IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon) {
  return &daemon->settings;
}

IotaWeaveCloud* iota_daemon_get_weave_cloud(IotaDaemon* daemon) {
  return &daemon->cloud;
}

void iota_daemon_destroy(IotaDaemon* daemon) {
  if (daemon == NULL) {
    return;
  }

  iota_weave_cloud_destroy(&daemon->cloud);
  iota_device_destroy(daemon->device);

  IOTA_FREE(daemon);
}

GoogDevice* iota_daemon_get_goog_device(IotaDaemon* daemon) {
  return (GoogDevice*)iota_device_get_trait(daemon->device, 0);
}
