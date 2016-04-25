// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/daemon.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "platform/host/curl_httpc.h"
#include "platform/host/posix_storage.h"
#include "platform/host/posix_time.h"

struct IotaDaemon_ {
  IotaDevice* device;
  IotaSettings settings;
  IotaTimeProvider* time;
  IotaStorageProvider* storage;
  IotaHttpClientProvider* httpc;
  IotaWeaveCloud cloud;
};

IotaDaemon* iota_daemon_create(IotaTrait** traits,
                               size_t trait_count,
                               const char* name) {
  IotaDaemon* daemon = (IotaDaemon*)malloc(sizeof(IotaDaemon));
  *daemon = (IotaDaemon){.device = iota_device_create(traits, trait_count)};

  // TODO(jmccullough): Read settings from somewhere.
  // Keys owners:
  //   avakulenko@google.com
  //   gene@chromium.org
  //   vitalybuka@chromium.org
  daemon->settings.oauth2_api_key = "AIzaSyACK3oZtmIylUKXiTMqkZqfuRiCgQmQSAQ";
  daemon->settings.oauth2_client_id =
      "338428340000-vkb4p6h40c7kja1k3l70kke8t615cjit.apps.googleusercontent."
      "com";
  daemon->settings.oauth2_client_secret = "LS_iPYo_WIOE0m2VnLdduhnx";

#if 0
  const char* home = getenv("HOME");

  if (strlen(home) == 0 || strlen(name) == 0) {
    fprintf(stderr, "homedir missing or name empty\n");
    exit(-1);
  }

  char storage_root[512] = {};
  snprintf(storage_root, sizeof(storage_root), "%s/.iota/%s", home, name);

  daemon->storage = posix_iota_storage_provider_create(storage_root);
  if (daemon->storage == NULL) {
    fprintf(stderr,
            "Failed to initialize storage.  Attempting to use directory %s\n",
            storage_root);
    fprintf(stderr, "Try mkdir -p %s -m 0700\n", storage_root);
    exit(-1);
  }
#endif

  daemon->time = posix_iota_time_provider_create();

  daemon->httpc = curl_iota_httpc_create();
  daemon->cloud = iota_weave_cloud(&daemon->settings, daemon->device,
                                   daemon->httpc, daemon->time);

  return daemon;
}

IotaDevice* iota_daemon_get_device(IotaDaemon* daemon) {
  return daemon->device;
}

IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon) {
  return &daemon->settings;
}

void iota_daemon_run(IotaDaemon* daemon) {
  while (true) {
    sleep(1);
  }
}

void iota_daemon_register(IotaDaemon* daemon,
                          const char* registration_ticket,
                          IotaWeaveCloudRegistrationComplete complete_callback,
                          void* user_data) {
  iota_weave_cloud_register(&daemon->cloud, registration_ticket,
                            complete_callback, user_data);
}

void iota_daemon_destroy(IotaDaemon* daemon) {
  if (daemon == NULL) {
    return;
  }

  iota_device_destroy(daemon->device);

  if (daemon->httpc != NULL) {
    daemon->httpc->destroy(daemon->httpc);
    daemon->httpc = NULL;
  }

  if (daemon->time != NULL) {
    posix_iota_time_provider_destroy(daemon->time);
    daemon->time = NULL;
  }

  if (daemon->storage != NULL) {
    posix_iota_storage_provider_destroy(daemon->storage);
    daemon->storage = NULL;
  }

  free(daemon);
}
