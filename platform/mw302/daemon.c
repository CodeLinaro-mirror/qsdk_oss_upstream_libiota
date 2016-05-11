// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/daemon.h"

#include <assert.h>
#include <wm_os.h>
#include <app_framework.h>

#include "iota/alloc.h"
#include "platform/mw302/mw_httpc.h"
#include "platform/mw302/mw_time.h"
#include "platform/mw302/mw_storage.h"

static os_thread_stack_define(daemon_event_thread_stack, 8192);
static os_thread_t daemon_event_thread;

struct IotaDaemon_ {
  IotaDevice* device;
  IotaSettings settings;
  IotaWeaveCloud cloud;

  IotaTimeProvider* time;
  IotaStorageProvider* storage;
  IotaHttpClientProvider* httpc;
};

IotaDaemon* iota_daemon_create(IotaTrait** traits,
                               size_t trait_count,
                               const char* name) {
  IotaDaemon* daemon = (IotaDaemon*)IOTA_ALLOC(sizeof(IotaDaemon));
  *daemon = (IotaDaemon){
      .device = iota_device_create(traits, trait_count),
      .time = iota_mw_time_provider_create(),
      .storage = mw_iota_storage_provider_create("FIXME: app_psm_hnd"),
      .httpc = mw_iota_httpc_create(),
  };

  daemon->cloud = iota_weave_cloud(&daemon->settings, daemon->device,
                                   daemon->httpc, daemon->time);

  return daemon;
}

static void daemon_event_main_(os_thread_arg_t arg) {
  IotaDaemon* daemon = (IotaDaemon*)arg;

  while (1) {
    // Run active work from the cloud.
    while (iota_weave_cloud_run_once(&daemon->cloud)) {
    }

    // Save changed settings.
    if (iota_settings_has_changes(&daemon->settings)) {
      // TODO(jmccullough): put the scratch buffer somewhere.
      uint8_t scratch_bytes[4096];
      IotaBuffer scratch_buf =
          iota_buffer(scratch_bytes, 0, sizeof(scratch_bytes));
      iota_settings_save(&daemon->settings, &scratch_buf, daemon->storage);
    }

    if (daemon->httpc) {
      mw_iota_httpc_run_once(daemon->httpc, 1000);
    }
  }
}

void iota_daemon_run_in_background(IotaDaemon* daemon) {
  int ret =
      os_thread_create(&daemon_event_thread, "iota_daemon", daemon_event_main_,
                       (void*)daemon, &daemon_event_thread_stack, OS_PRIO_3);

  if (ret) {
    assert(false);
  }
}

void iota_daemon_register(IotaDaemon* daemon,
                          const char* registration_ticket,
                          IotaWeaveCloudRegistrationComplete complete_callback,
                          void* user_data) {
  iota_weave_cloud_register(&daemon->cloud, registration_ticket,
                            complete_callback, user_data);
}
