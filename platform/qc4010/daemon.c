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

#include "platform/qc4010/daemon.h"

#include "base.h"
#include "qcom_timer.h"

#include "threadx/tx_api.h"

#include "iota/alloc.h"
#include "platform/qc4010/qc_httpc.h"
#include "platform/qc4010/qc_log.h"
#include "platform/qc4010/qc_storage.h"
#include "platform/qc4010/qc_time.h"

/**
 * The DaemonEvent structure is used to pass requests from other threads into
 * the daemon event processing thread.
 */
typedef enum {
  kDaemonEventTypeUnknown = 0,
  kDaemonEventTypeRegister = 1,
  kDaemonEventTypeApplicationJob = 2,
} DaemonEventType;

typedef struct {
  DaemonEventType type;
  union {
    struct {
      const char* ticket;
      IotaWeaveCloudRegistrationComplete callback;
      void* user_data;
    } registration;
    struct {
      QcIotaDaemonApplicationCallback callback;
      void* user_data;
    } application_job;
  } u;
} DaemonEvent;

typedef struct {
  IotaDaemon base;
  volatile bool is_connected;
  TX_SEMAPHORE* exit_semaphore;  // Semaphore that when set signals the main
                                 // event loop to exit. It also notifies the CLI
                                 // thread when it has cleaned up its resources
                                 // and exited.
} QcIotaDaemon;

/**
 * Arguments used when creating the daemon.
 *
 * The semaphore remains alive until signaled on creation
 * completion.
 */
typedef struct {
  QcIotaDaemonBuilderCallback builder;
  TX_SEMAPHORE semaphore;
} CreateArgs_;

/**
 * A parameter used to block for registration completion over the DaemonEvent.
 *
 * The iota_daemon_register call creates the semaphore and cleans up
 * on completion.
 */
typedef struct {
  TX_SEMAPHORE semaphore;
  IotaStatus status;
} RegistrationResult_;

/**
 * Daemon Stack and Thread related parameters.
 * TODO(borthakur): Investigate appropriate priorities and time
 * slices for iota daemon thread.
 */
static const ULONG kIotaDaemonStackSize = 32 * 1024;
static const ULONG kIotaDaemonPoolSize = 32 * 1024 + 256;
static const ULONG kIotaDaemonPriority = 16;
static const ULONG kIotaDaemonPreemptThreshold = 16;
static const ULONG kIotaDaemonTimeSlice = 4;
static char daemon_queue_pool_[2 * sizeof(DaemonEvent)];
static void* daemon_pool_memory_;
static TX_QUEUE daemon_queue_;
static TX_THREAD daemon_event_thread_;
static TX_BYTE_POOL iota_daemon_pool_;

static void process_queue_(IotaDaemon* daemon) {
  DaemonEvent event;

  int rv = tx_queue_receive(&daemon_queue_, &event, TX_NO_WAIT);
  if (rv == TX_QUEUE_EMPTY) {
    return;
  }
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("Error receiving from queue %d", rv);
    return;
  }

  QC_IOTA_LOG("Starting job execution");
  switch (event.type) {
    case kDaemonEventTypeRegister:
      iota_weave_cloud_register(daemon->cloud, event.u.registration.ticket,
                                event.u.registration.callback,
                                event.u.registration.user_data);

      RegistrationResult_* result =
          (RegistrationResult_*)event.u.registration.user_data;
      // Finished sending registration request, unblock calling thread.
      tx_semaphore_put(&result->semaphore);
      break;

    case kDaemonEventTypeApplicationJob:
      if (event.u.application_job.callback != NULL) {
        event.u.application_job.callback(event.u.application_job.user_data);
      }
      break;

    default:
      QC_IOTA_LOG("unknown event type %d", event.type);
      break;
  }
}

static void daemon_event_main_(ULONG arg) {
  QC_IOTA_LOG("Daemon thread started");

  CreateArgs_* create_args = (CreateArgs_*)arg;
  IotaDaemon* daemon = create_args->builder();
  QcIotaDaemon* qc_daemon = (QcIotaDaemon*)daemon;

  tx_semaphore_put(&create_args->semaphore);

  QC_IOTA_LOG("Running iota_daemon, registration=%d, is_connected=%d",
              is_iota_weave_cloud_registered(daemon->cloud),
              qc_daemon->is_connected);
  if (!qc_daemon->is_connected) {
    QC_IOTA_LOG("Daemon not connected, try iota-connect");
  }

  while (!qc_daemon->exit_semaphore) {
    // Process any events.
    process_queue_(daemon);

    if (!qc_daemon->is_connected) {
      qcom_thread_msleep(5000);
      continue;
    }

    // Run active work from the cloud.
    while (iota_weave_cloud_run_once(daemon->cloud)) {
    }

    if (daemon->providers.httpc) {
      qc_iota_httpc_run_once(daemon->providers.httpc, 1000);
    }
  }

  // Destroy the providers.
  if (daemon->providers.httpc != NULL) {
    daemon->providers.httpc->destroy(daemon->providers.httpc);
  }
  if (daemon->providers.storage != NULL) {
    qc_iota_storage_provider_destroy(daemon->providers.storage);
  }
  if (daemon->providers.time != NULL) {
    qc_iota_time_provider_destroy(daemon->providers.time);
  }

  // Save the semaphore pointer for signaling the CLI thread
  TX_SEMAPHORE* daemon_exit_semaphore = qc_daemon->exit_semaphore;

  // Destroy the daemon.
  iota_daemon_destroy(daemon);

  tx_semaphore_put(daemon_exit_semaphore);
  QC_IOTA_LOG("Daemon thread terminated");
}

void qc_iota_daemon_create_and_run(QcIotaDaemonBuilderCallback builder) {
  // TODO(borthakur): Since queue job sizes are expressed as multiples of
  // 4 bytes, the event size here is divided by 4. Investigate if this is safe.
  UINT rv =
      tx_queue_create(&daemon_queue_, "iota_daemon_q", sizeof(DaemonEvent) / 4,
                      &daemon_queue_pool_, sizeof(daemon_queue_pool_));
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("queue creation failed with code: %d", rv);
    return;
  }
  QC_IOTA_LOG("Daemon queue created");

  CreateArgs_ create_args = {.builder = builder};
  rv = tx_semaphore_create(&create_args.semaphore, "iota_daemon_semaphore", 0);
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("semaphore create failed with code: %d", rv);
    return;
  }

  daemon_pool_memory_ = IOTA_ALLOC(kIotaDaemonPoolSize);
  if (daemon_pool_memory_ == NULL) {
    QC_IOTA_LOG("Error allocating the daemon pool");
    return;
  }
  rv = tx_byte_pool_create(&iota_daemon_pool_, "iota_pool", daemon_pool_memory_,
                           kIotaDaemonPoolSize);
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("Error creating byte pool with code: %d", rv);
    return;
  }
  QC_IOTA_LOG("Byte pool created");

  CHAR* daemon_stack;
  rv = tx_byte_allocate(&iota_daemon_pool_, (VOID**)&daemon_stack,
                        kIotaDaemonStackSize, TX_NO_WAIT);
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("Error allocating stack for thread with code: %d", rv);
    return;
  }
  QC_IOTA_LOG("%d Bytes allocated for stack", kIotaDaemonStackSize);

  rv =
      tx_thread_create(&daemon_event_thread_, "iota_daemon", daemon_event_main_,
                       (ULONG)&create_args, daemon_stack, kIotaDaemonStackSize,
                       kIotaDaemonPriority, kIotaDaemonPreemptThreshold,
                       kIotaDaemonTimeSlice, TX_AUTO_START);
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("Thread Creation Failed with code: %d", rv);
    return;
  }
  QC_IOTA_LOG("Daemon thread created");

  // Block for daemon creation.
  tx_semaphore_get(&create_args.semaphore, TX_WAIT_FOREVER);
  // Done with the creation arguments.
  tx_semaphore_delete(&create_args.semaphore);

  QC_IOTA_LOG("Console thread returning from daemon create and run");
}

IotaDaemon* qc_iota_daemon_create(IotaDevice* device,
                                  const char* name,
                                  const IotaOauth2Keys* oauth2_keys) {
  QcIotaDaemon* qc_daemon = (QcIotaDaemon*)IOTA_ALLOC(sizeof(QcIotaDaemon));
  *qc_daemon = (QcIotaDaemon){
      .base =
          (IotaDaemon){
              .device = device,
              .providers =
                  (IotaProviders){
                      .time = qc_iota_time_provider_create(),
                      .storage = qc_iota_storage_provider_create(),
                      .httpc = qc_iota_httpc_create(),
                  },
          },
      .is_connected = false,
      .exit_semaphore = NULL,
  };

  IotaDaemon* daemon = (IotaDaemon*)qc_daemon;
  daemon->settings.oauth2_keys = *oauth2_keys;

  daemon->cloud = iota_weave_cloud_create(&daemon->settings, daemon->device,
                                          &daemon->providers);

  return daemon;
}

static void register_callback_(IotaWeaveCloud* cloud,
                               IotaStatus status,
                               void* data) {
  RegistrationResult_* result = (RegistrationResult_*)data;

  if (!is_iota_status_success(status)) {
    QC_IOTA_LOG("Registration Failed, Status=%d.", status);
  } else {
    QC_IOTA_LOG("Registration Succeeded.");
  }

  result->status = status;
}

IotaStatus qc_iota_daemon_register(IotaDaemon* daemon,
                                   const char* registration_ticket) {
  QcIotaDaemon* qc_daemon = (QcIotaDaemon*)daemon;
  if (!qc_daemon->is_connected) {
    QC_IOTA_LOG("refusing to register without wifi connection");
    return kIotaStatusRegistrationFailedInit;
  }

  RegistrationResult_ result = {};
  int rv =
      tx_semaphore_create(&result.semaphore, "iota_registration_semaphore", 0);
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("registration semaphore creation failed with code: %d", rv);
    return kIotaStatusRegistrationFailedInit;
  }

  DaemonEvent registration_event = {
      .type = kDaemonEventTypeRegister,
      .u.registration = {.ticket = registration_ticket,
                         .callback = register_callback_,
                         .user_data = (void*)&result}};

  tx_queue_send(&daemon_queue_, &registration_event, TX_WAIT_FOREVER);

  QC_IOTA_LOG("Waiting for sending registration request");
  tx_semaphore_get(&result.semaphore, TX_WAIT_FOREVER);
  tx_semaphore_delete(&result.semaphore);
  return result.status;
}

static void qc_iota_daemon_connect_callback_(void* user_data) {
  IotaDaemon* daemon = (IotaDaemon*)user_data;
  QcIotaDaemon* qc_daemon = (QcIotaDaemon*)user_data;
  if (daemon->providers.httpc->set_connected != NULL) {
    daemon->providers.httpc->set_connected(daemon->providers.httpc, true);
  }
  qc_daemon->is_connected = true;
}

static void qc_iota_daemon_disconnect_callback_(void* user_data) {
  IotaDaemon* daemon = (IotaDaemon*)user_data;
  QcIotaDaemon* qc_daemon = (QcIotaDaemon*)user_data;
  if (daemon->providers.httpc->set_connected != NULL) {
    daemon->providers.httpc->set_connected(daemon->providers.httpc, false);
    qc_iota_httpc_run_once(daemon->providers.httpc, 0);
  }
  qc_daemon->is_connected = false;
}

void qc_iota_daemon_set_connected(IotaDaemon* daemon, bool is_connected) {
  QC_IOTA_LOG("Daemon %sconnected", is_connected ? "" : "dis");
  if (is_connected) {
    qc_iota_daemon_queue_application_job(
        daemon, qc_iota_daemon_connect_callback_, (void*)daemon);
  } else {
    qc_iota_daemon_queue_application_job(
        daemon, qc_iota_daemon_disconnect_callback_, (void*)daemon);
  }
}

void qc_iota_daemon_queue_application_job(
    IotaDaemon* daemon,
    QcIotaDaemonApplicationCallback callback,
    void* context) {
  DaemonEvent application_job_event = {
      .type = kDaemonEventTypeApplicationJob,
      .u.application_job =
          {
              .callback = callback, .user_data = context,
          },
  };

  tx_queue_send(&daemon_queue_, &application_job_event, TX_WAIT_FOREVER);
}

void qc_iota_daemon_destroy(IotaDaemon* daemon) {
  QcIotaDaemon* qc_daemon = (QcIotaDaemon*)daemon;
  if (qc_daemon->exit_semaphore != NULL) {
    return;
  }

  TX_SEMAPHORE daemon_exit_semaphore;
  UINT rv = tx_semaphore_create(&daemon_exit_semaphore,
                                "iota_daemon_destroy_semaphore", 0);
  if (rv != TX_SUCCESS) {
    QC_IOTA_LOG("semaphore create failed with code: %d", rv);
    return;
  }
  qc_daemon->exit_semaphore = &daemon_exit_semaphore;

  // Wait for daemon to destroy exit event loop and destroy its resources.
  tx_semaphore_get(&daemon_exit_semaphore, TX_WAIT_FOREVER);
  tx_semaphore_delete(&daemon_exit_semaphore);

  tx_thread_delete(&daemon_event_thread_);
  tx_byte_release(&iota_daemon_pool_);
  tx_byte_pool_delete(&iota_daemon_pool_);
  IOTA_FREE(daemon_pool_memory_);
  daemon_pool_memory_ = NULL;
  tx_queue_delete(&daemon_queue_);
  QC_IOTA_LOG("Daemon destroyed");
}
