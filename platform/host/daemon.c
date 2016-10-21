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

#include <errno.h>
#include <mqueue.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#include "iota/alloc.h"
#include "iota/version.h"
#include "platform/host/curl_httpc.h"
#include "platform/host/posix_storage.h"
#include "platform/host/posix_time.h"
#include "src/log.h"

#define HOST_IOTA_JOB_QUEUE_NAME "/iota-jobs"

typedef struct {
  IotaDaemon base;

  // TODO(prashanthsw):
  // Replace mqueue with a more appropriate in-process work queue.
  mqd_t writer_queue;
  mqd_t reader_queue;
  sem_t* exit_semaphore;
  volatile bool is_connected;
  bool provider_ownership;
} HostIotaDaemon;

typedef enum {
  kDaemonEventTypeUnknown = 0,
  kDaemonEventTypeApplicationJob = 1,
  kDaemonEventTypeRegistrationJob = 2,
  kDaemonEventTypeConnectivityJob = 3,
  kDaemonEventTypeWipeoutJob = 4,
  kDaemonEventTypeSetEventCallback = 5,
} DaemonEventType;

typedef struct {
  DaemonEventType type;
  union {
    struct {
      HostIotaDaemonApplicationCallback callback;
      void* user_data;
    } application_job;
    struct {
      IotaWeaveCloudRegistrationComplete callback;
      const char* ticket;
      void* user_data;
    } registration_job;
    struct {
      bool is_connected;
    } connectivity_job;
    struct {
      IotaWeaveCloudEventCallback callback;
      void* callback_data;
    } set_callback_job;
  } u;
} DaemonEvent;

typedef struct {
  HostIotaDaemonBuilderCallback builder;
  mqd_t writer_queue;
  sem_t* semaphore;
} CreateArgs_;

typedef struct {
  HostIotaDaemonRegistrationCallback callback;
  void* user_data;
  IotaStatus status;
  sem_t semaphore;
} RegistrationResult_;

static void process_queue_(IotaDaemon* daemon) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;

  DaemonEvent event;
  struct mq_attr attr;
  unsigned int priority;

  mq_getattr(host_daemon->reader_queue, &attr);
  if (attr.mq_curmsgs != 0) {
    while (mq_receive(host_daemon->reader_queue, (char*)&event,
                      sizeof(DaemonEvent), &priority) != -1) {
      switch (event.type) {
        case kDaemonEventTypeApplicationJob:
          event.u.application_job.callback(event.u.application_job.user_data);
          break;
        case kDaemonEventTypeRegistrationJob: {
          RegistrationResult_* result = event.u.registration_job.user_data;
          if (!host_daemon->is_connected) {
            IOTA_LOG_INFO("No network connection, unable to register.");
            result->callback(kIotaStatusRegistrationFailedInit,
                             result->user_data);
          } else {
            IOTA_LOG_INFO("Registering with ticket %s",
                          event.u.registration_job.ticket);
            iota_weave_cloud_register(
                daemon->cloud, event.u.registration_job.ticket,
                event.u.registration_job.callback, result);
          }
          break;
        }
        case kDaemonEventTypeConnectivityJob:
          host_daemon->is_connected = event.u.connectivity_job.is_connected;
          if (daemon->providers.httpc->set_connected != NULL) {
            daemon->providers.httpc->set_connected(
                daemon->providers.httpc, event.u.connectivity_job.is_connected);
          }
          IOTA_LOG_INFO("Daemon %sconnected.", host_daemon->is_connected ? "" : "dis");
          break;

        case kDaemonEventTypeWipeoutJob:
          iota_weave_cloud_wipeout(daemon->cloud);
          break;

        case kDaemonEventTypeSetEventCallback:
          iota_weave_cloud_set_event_callback(daemon->cloud,
                                              event.u.set_callback_job.callback,
                                              event.u.set_callback_job.callback_data);
          break;

        default:
          IOTA_LOG_ERROR("Unknown job type posted to queue.");
          break;
      }
    }
  }
}

static void registration_callback_(IotaWeaveCloud* cloud, IotaStatus status, void* context) {
  RegistrationResult_* result = (RegistrationResult_*)context;
  result->callback(status, result->user_data);
  sem_post(&result->semaphore);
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

static void host_iota_daemon_destroy_(IotaDaemon* daemon) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;
  mq_unlink(HOST_IOTA_JOB_QUEUE_NAME);
  if (host_daemon->provider_ownership) {
    provider_destroy_(&daemon->providers);
  }
  iota_daemon_destroy(daemon);
}

static void host_iota_daemon_run_(void* args) {
  IOTA_LOG_INFO("Daemon thread started.");
  CreateArgs_* create_args = (CreateArgs_*)args;

  mqd_t reader_queue = mq_open(HOST_IOTA_JOB_QUEUE_NAME, O_RDWR | O_NONBLOCK);
  if (reader_queue == -1) {
    IOTA_LOG_ERROR("Unable to open POSIX queue: %s", strerror(errno));
    sem_post(create_args->semaphore);
    // TODO(prashanthsw): Add a status field to CreateArgs to return.
    return;
  }

  HostIotaDaemon* host_daemon = (HostIotaDaemon*)create_args->builder();
  IotaDaemon* daemon = (IotaDaemon*)host_daemon;

  if (!host_daemon) {
    IOTA_LOG_ERROR("Daemon was not created.");
    sem_post(create_args->semaphore);
    return;
  }

  host_daemon->writer_queue = create_args->writer_queue;
  host_daemon->reader_queue = reader_queue;

  if (!host_daemon->is_connected) {
    IOTA_LOG_INFO("Daemon not connected, check your internet connection.");
  }

  sem_post(create_args->semaphore);
  host_daemon->exit_semaphore = NULL;
  while (host_daemon->exit_semaphore == NULL) {
    process_queue_(daemon);
    if (!host_daemon->is_connected) {
      sleep(5);
      continue;
    }
    if (!iota_weave_cloud_run_once(daemon->cloud)) {
      curl_iota_httpc_execute(daemon->providers.httpc, 1000 /* ms */);
    }
  }

  IOTA_LOG_INFO("Exited daemon loop.");
  host_iota_daemon_destroy_(daemon);
  sem_post(host_daemon->exit_semaphore);
}

IotaStatus host_iota_daemon_register(
    IotaDaemon* daemon,
    const char* ticket,
    HostIotaDaemonRegistrationCallback callback,
    void* context) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*) daemon;
  RegistrationResult_ result = {.callback = callback, .user_data = context};

  if (sem_init(&result.semaphore, 0, 0) == -1) {
    IOTA_LOG_ERROR("Unable to create POSIX semaphore");
    return kIotaStatusRegistrationFailedInit;
  }

  DaemonEvent registration_event = {
      .type = kDaemonEventTypeRegistrationJob,
      .u.registration_job = {.ticket = ticket,
                             .callback = registration_callback_,
                             .user_data = (void*)&result}};

  if (mq_send(host_daemon->writer_queue, (char*)&registration_event,
              sizeof(DaemonEvent), 0)) {
    IOTA_LOG_ERROR("Unable to place message in queue: %s", strerror(errno));
    sem_destroy(&result.semaphore);
    return kIotaStatusRegistrationFailedInit;
  }

  IOTA_LOG_INFO("Waiting for registration message to be sent.");
  sem_wait(&result.semaphore);
  sem_destroy(&result.semaphore);
  return result.status;
}

void host_iota_daemon_queue_application_job(IotaDaemon* daemon, HostIotaDaemonApplicationCallback callback, void* context) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*) daemon;
  DaemonEvent application_event = {
    .type = kDaemonEventTypeApplicationJob,
    .u.application_job = { .callback = callback,
                           .user_data = context }
  };
  if (mq_send(host_daemon->writer_queue, (char*)&application_event,
              sizeof(DaemonEvent), 0)) {
    IOTA_LOG_ERROR("Unable to place message in queue");
    return;
  }
}

void host_iota_daemon_wipeout(IotaDaemon* daemon) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;
  DaemonEvent wipeout_event = {.type = kDaemonEventTypeWipeoutJob};
  if (mq_send(host_daemon->writer_queue, (char*)&wipeout_event,
              sizeof(DaemonEvent), 0)) {
    IOTA_LOG_ERROR("Unable to place message in queue");
    return;
  }
}

void host_iota_daemon_set_event_callback(IotaDaemon* daemon,
                                         IotaWeaveCloudEventCallback callback,
                                         void* callback_data) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;
  DaemonEvent set_callback_event = {
    .type = kDaemonEventTypeSetEventCallback,
    .u.set_callback_job = {
      .callback = callback,
      .callback_data = callback_data
    }
  };
  if (mq_send(host_daemon->writer_queue, (char*)&set_callback_event,
              sizeof(DaemonEvent), 0)) {
    IOTA_LOG_ERROR("Unable to place message in queue");
    return;
  }
}

void host_iota_daemon_set_connected(IotaDaemon* daemon, bool state) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*) daemon;
  if (daemon == NULL) {
    IOTA_LOG_ERROR("Daemon is not initialized");
    return;
  }

  DaemonEvent connectivity_event = {
    .type = kDaemonEventTypeConnectivityJob,
    .u.connectivity_job = { .is_connected = state }
  };
  if (mq_send(host_daemon->writer_queue, (char*)&connectivity_event,
              sizeof(DaemonEvent), 0)) {
    IOTA_LOG_ERROR("Unable to place message in queue");
    return;
  }
}

void host_iota_daemon_stop_and_destroy(IotaDaemon* daemon) {
  HostIotaDaemon* host_daemon = (HostIotaDaemon*)daemon;
  if (!host_daemon || host_daemon->exit_semaphore) {
    IOTA_LOG_ERROR("Daemon is already destroyed or destroy is ongoing.");
    return;
  }

  sem_t exit_semaphore;
  if (sem_init(&exit_semaphore, 0, 0) == -1) {
    IOTA_LOG_ERROR("Unable to create POSIX semaphore");
    return;
  }

  IOTA_LOG_INFO("Waiting for daemon to shutdown.");
  host_daemon->exit_semaphore = &exit_semaphore;
  sem_wait(&exit_semaphore);

  IOTA_LOG_INFO("Daemon has been destroyed.");
  sem_destroy(&exit_semaphore);
}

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
  providers.httpc = curl_iota_httpc_create();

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

void host_iota_daemon_create_and_run(HostIotaDaemonBuilderCallback builder) {
  struct mq_attr attr;
  mqd_t writer_queue;
  int rv;

  // Creating POSIX message queue.
  attr.mq_maxmsg = 10;
  attr.mq_msgsize = sizeof(DaemonEvent);
  attr.mq_flags = 0;

  writer_queue = mq_open(HOST_IOTA_JOB_QUEUE_NAME, O_RDWR | O_CREAT,
                         S_IRUSR | S_IWUSR, &attr);

  if (writer_queue == -1) {
    IOTA_LOG_ERROR("Unable to create POSIX queue: %s", strerror(errno));
    return;
  }

  // Creating POSIX semaphore.
  sem_t semaphore;
  rv = sem_init(&semaphore, 0, 0);
  if (rv == -1) {
    IOTA_LOG_ERROR("Unable to create POSIX sempahore.");
    return;
  }

  // Creating POSIX thread.
  CreateArgs_ create_args = {.builder = builder,
                             .semaphore = &semaphore,
                             .writer_queue = writer_queue};

  pthread_t tid;
  if (pthread_create(&tid, NULL, (void*)host_iota_daemon_run_, &create_args)) {
    IOTA_LOG_ERROR("Unable to create POSIX thread.");
    return;
  }

  // Block for daemon creation.
  sem_wait(&semaphore);
  // Done with the creation arguments.
  sem_destroy(&semaphore);

  IOTA_LOG_INFO("Console thread returning from daemon create and run.");
}
