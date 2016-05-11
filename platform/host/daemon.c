// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/daemon.h"

#include <stdio.h>
#include <unistd.h>

#include "iota/alloc.h"
#include "platform/host/curl_httpc.h"
#include "platform/host/posix_storage.h"
#include "platform/host/posix_time.h"

struct IotaDaemon_ {
  IotaDevice* device;
  IotaSettings settings;
  IotaWeaveCloud cloud;
  IotaDaemonProviders providers;
  bool provider_ownership;
  volatile bool active;
};

IotaDaemon* iota_daemon_create(IotaTrait** traits,
                               size_t trait_count,
                               const char* name) {
  IotaDaemonProviders providers = {};

  const char* home = getenv("HOME");

  if (strlen(home) == 0 || strlen(name) == 0) {
    fprintf(stderr, "homedir missing or name empty\n");
    exit(-1);
  }

  char storage_root[512] = {};
  snprintf(storage_root, sizeof(storage_root), "%s/.iota/%s", home, name);

  providers.storage = posix_iota_storage_provider_create(storage_root);
  if (providers.storage == NULL) {
    fprintf(stderr,
            "Failed to initialize storage.  Attempting to use directory %s\n",
            storage_root);
    fprintf(stderr, "Try mkdir -p %s -m 0700\n", storage_root);
    exit(-1);
  }

  providers.time = posix_iota_time_provider_create();
  providers.httpc = curl_iota_httpc_create();

  IotaDaemon* daemon =
      iota_daemon_create_with_providers(traits, trait_count, name, providers);
  daemon->provider_ownership = true;
  return daemon;
}

IotaDaemon* iota_daemon_create_with_providers(IotaTrait** traits,
                                              size_t trait_count,
                                              const char* name,
                                              IotaDaemonProviders providers) {
  IotaDaemon* daemon = (IotaDaemon*)IOTA_ALLOC(sizeof(IotaDaemon));
  *daemon = (IotaDaemon){.device = iota_device_create(traits, trait_count),
                         .providers = providers};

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

  // TODO(jmccullough): put the scratch buffer somewhere.
  uint8_t scratch_bytes[4096];
  IotaBuffer scratch_buf = iota_buffer(scratch_bytes, 0, sizeof(scratch_bytes));

  IotaStatus load_status = iota_settings_load(&daemon->settings, &scratch_buf,
                                              daemon->providers.storage);
  if (!iota_status_is_success(load_status) &&
      load_status != kIotaStatusStorageNotFound) {
    fprintf(stderr, "Failed to load settings: %d\n", load_status);
  }

  daemon->cloud =
      iota_weave_cloud(&daemon->settings, daemon->device,
                       daemon->providers.httpc, daemon->providers.time);

  return daemon;
}

IotaDevice* iota_daemon_get_device(IotaDaemon* daemon) {
  return daemon->device;
}

IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon) {
  return &daemon->settings;
}

IotaWeaveCloud* iota_daemon_get_weave_cloud(IotaDaemon* daemon) {
  return &daemon->cloud;
}

void iota_daemon_run(IotaDaemon* daemon) {
  daemon->active = true;
  while (daemon->active) {
    if (!iota_daemon_run_once(daemon)) {
      curl_iota_httpc_execute(daemon->providers.httpc, 1000 /* ms */);
    }
  }
}

void iota_daemon_shutdown(IotaDaemon* daemon) {
  daemon->active = false;
}

bool iota_daemon_run_once(IotaDaemon* daemon) {
  bool more_work = false;
  if (iota_settings_has_changes(&daemon->settings)) {
    // TODO(jmccullough): put the scratch buffer somewhere.
    uint8_t scratch_bytes[4096];
    IotaBuffer scratch_buf =
        iota_buffer(scratch_bytes, 0, sizeof(scratch_bytes));
    iota_settings_save(&daemon->settings, &scratch_buf,
                       daemon->providers.storage);
    more_work = true;
  }
  more_work |= iota_weave_cloud_run_once(&daemon->cloud);
  return more_work;
}

void iota_daemon_register(IotaDaemon* daemon,
                          const char* registration_ticket,
                          IotaWeaveCloudRegistrationComplete complete_callback,
                          void* user_data) {
  iota_weave_cloud_register(&daemon->cloud, registration_ticket,
                            complete_callback, user_data);
}

static void provider_destroy_(IotaDaemonProviders* providers) {
  if (providers->httpc != NULL) {
    providers->httpc->destroy(providers->httpc);
  }

  // TODO(borathakur): Consider adding a destroy pointer to the time and storage
  // provider to simplify the ownership story.
  if (providers->time != NULL) {
    posix_iota_time_provider_destroy(providers->time);
  }

  if (providers->storage != NULL) {
    posix_iota_storage_provider_destroy(providers->storage);
  }

  *providers = (IotaDaemonProviders){};
}

void iota_daemon_destroy(IotaDaemon* daemon) {
  if (daemon == NULL) {
    return;
  }

  iota_weave_cloud_destroy(&daemon->cloud);
  iota_device_destroy(daemon->device);

  if (daemon->provider_ownership) {
    provider_destroy_(&daemon->providers);
  }

  IOTA_FREE(daemon);
}
