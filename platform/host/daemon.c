/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "platform/host/daemon.h"

#include <stdio.h>
#include <unistd.h>

#include "iota/alloc.h"
#include "iota/version.h"
#include "platform/host/curl_httpc.h"
#include "platform/host/posix_storage.h"
#include "platform/host/posix_time.h"
#include "src/log.h"

typedef struct {
  IotaDaemon base;

  bool provider_ownership;
  volatile bool active;
} HostIotaDaemon;

IotaDaemon* host_iota_daemon_create(IotaDevice* device,
                                    const char* name,
                                    HostIotaDaemonOptions options) {
  IotaProviders providers = {};

  if (strlen(name) == 0) {
    IOTA_LOG_ERROR("name empty, the device must specify a name");
    exit(-1);
  }

  char storage_root[512] = {};
  if (options.storage_base_path == NULL) {
    const char* home = getenv("HOME");
    if (home == NULL || strlen(home) == 0) {
      IOTA_LOG_ERROR(
          "HOME var not found or empty.  Use storage_base_path in host "
          "options.");
      exit(-1);
    }
    snprintf(storage_root, sizeof(storage_root), "%s/.iota/%s", home, name);
  } else {
    snprintf(storage_root, sizeof(storage_root), "%s/%s",
             options.storage_base_path, name);
  }

  providers.storage = posix_iota_storage_provider_create(storage_root);
  if (providers.storage == NULL) {
    IOTA_LOG_ERROR(
        "Failed to initialize storage.  Attempting to use directory %s",
        storage_root);
    IOTA_LOG_ERROR("Try mkdir -p %s -m 0700", storage_root);
    exit(-1);
  }

  providers.time = posix_iota_time_provider_create();
  providers.httpc = curl_iota_httpc_create(options.cacert_file);

  HostIotaDaemon* host_daemon =
      (HostIotaDaemon*)host_iota_daemon_create_with_providers(
          device, options.oauth2_keys, providers);
  host_daemon->provider_ownership = true;

  return (IotaDaemon*)host_daemon;
}

IotaDaemon* host_iota_daemon_create_with_providers(
    IotaDevice* device,
    const IotaOauth2Keys* oauth2_keys,
    IotaProviders providers) {
  HostIotaDaemon* host_daemon =
      (HostIotaDaemon*)IOTA_ALLOC(sizeof(HostIotaDaemon));
  *host_daemon = (HostIotaDaemon){
      .base = (IotaDaemon){.device = device, .providers = providers}};

  IotaDaemon* daemon = (IotaDaemon*)host_daemon;

  daemon->settings.oauth2_keys = *oauth2_keys;

  daemon->cloud = iota_weave_cloud_create(&daemon->settings, daemon->device,
                                          &daemon->providers);

  IOTA_LOG_INFO("Iota Daemon created, version: %s", IOTA_VERSION_STRING);
  return daemon;
}

void host_iota_daemon_register(
    IotaDaemon* daemon,
    const char* registration_ticket,
    IotaWeaveCloudRegistrationComplete complete_callback,
    void* user_data) {
  iota_weave_cloud_register(daemon->cloud, registration_ticket,
                            complete_callback, user_data);
}

void host_iota_daemon_run(IotaDaemon* daemon) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;
  host_daemon->active = true;
  while (host_daemon->active) {
    if (!host_iota_daemon_run_once(daemon)) {
      curl_iota_httpc_execute(daemon->providers.httpc, 1000 /* ms */);
    }
  }
}

void host_iota_daemon_shutdown(IotaDaemon* daemon) {
  ((HostIotaDaemon*)daemon)->active = false;
}

bool host_iota_daemon_run_once(IotaDaemon* daemon) {
  return iota_weave_cloud_run_once(daemon->cloud);
}

static void provider_destroy_(IotaProviders* providers) {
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

  *providers = (IotaProviders){};
}

void host_iota_daemon_destroy(IotaDaemon* daemon) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;
  if (host_daemon->provider_ownership) {
    provider_destroy_(&daemon->providers);
  }
  iota_daemon_destroy(daemon);
}
