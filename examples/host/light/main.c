// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/brightness.h"
#include "iota/trait/onoff.h"
#include "platform/host/daemon.h"
#include "src/log.h"

int main(int argc, const char** argv) {
  IOTA_LOG_INFO("Starting light example.\n");

  IotaOnOffTrait* onoff = iota_onoff_trait_create("switch");
  IotaBrightnessTrait* bright = iota_brightness_trait_create("dimmer");

  IotaTrait* traits[] = {(IotaTrait*)onoff, (IotaTrait*)bright};

  IotaDaemon* daemon =
      iota_daemon_create(traits, iota_traits_count(sizeof(traits)));

  iota_daemon_run(daemon);

  iota_daemon_destroy(daemon);

  return 0;
}
