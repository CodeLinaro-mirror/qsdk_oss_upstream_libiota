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

/**
 * The DaemonEvent structure is used to pass requests from other threads into
 * the daemon event processing thread.
 */
typedef enum {
  kDaemonEventTypeUnknown = 0,
  kDaemonEventTypeRegister = 1,
} DaemonEventType;

typedef struct {
  DaemonEventType type;
  union {
    struct {
      const char* ticket;
      IotaWeaveCloudRegistrationComplete callback;
      void* user_data;
    } registration;
  };
} DaemonEvent;

struct IotaDaemon_ {
  IotaDevice* device;
  IotaSettings settings;
  IotaWeaveCloud cloud;

  IotaProviders providers;

  volatile bool is_connected;
};

/**
 * Arguments used when creating the daemon.
 *
 * The semaphore remains alive until signaled on creation completion.
 */
typedef struct {
  IotaDaemonBuilderCallback builder;
  os_semaphore_t sem;
} CreateArgs_;

/**
 * A parameter used to block for registration completion over the DaemonEvent.
 *
 * The iota_daemon_register call creates the semaphore and cleans up on
 * completion.
 */
typedef struct {
  os_semaphore_t sem;
  IotaStatus status;
} RegistrationResult_;

static const char kLogger[] = "iota_daemon";

static const char kApiKey[] = "AIzaSyACK3oZtmIylUKXiTMqkZqfuRiCgQmQSAQ";
static const char kClientId[] =
    "338428340000-vkb4p6h40c7kja1k3l70kke8t615cjit.apps.googleusercontent.com";
static const char kClientSecret[] = "LS_iPYo_WIOE0m2VnLdduhnx";

static os_thread_stack_define(daemon_event_thread_stack_, 16384);
static os_thread_t daemon_event_thread_;

static os_queue_pool_define(daemon_queue_pool_, 2 * sizeof(DaemonEvent));
static os_queue_t daemon_queue_;

static void process_queue_(IotaDaemon* daemon) {
  DaemonEvent event;
  int rv = os_queue_recv(&daemon_queue_, &event, OS_NO_WAIT);
  if (rv != WM_SUCCESS) {
    return;
  }

  switch (event.type) {
    case kDaemonEventTypeRegister:
      iota_weave_cloud_register(&daemon->cloud, event.registration.ticket,
                                event.registration.callback,
                                event.registration.user_data);
      break;
    default:
      wmlog_e(kLogger, "unknown event type %d", event.type);
      break;
  }
}

static void save_settings_(IotaDaemon* daemon) {
  // TODO(jmccullough): put the scratch buffer somewhere.
  uint8_t scratch_bytes[4096] = {};
  IotaBuffer scratch_buf = iota_buffer(scratch_bytes, 0, sizeof(scratch_bytes));
  IotaStatus status = iota_settings_save(&daemon->settings, &scratch_buf,
                                         daemon->providers.storage);
  if (!iota_status_is_success(status)) {
    wmlog_e(kLogger, "Error saving settings: %d", status);
  }
}

static void daemon_event_main_(os_thread_arg_t arg) {
  CreateArgs_* create_args = (CreateArgs_*)arg;

  IotaDaemon* daemon = create_args->builder();

  // All done.
  os_semaphore_put(&create_args->sem);

  wmlog(kLogger, "Running iota_daemon, registration=%d, is_connected=%d",
        iota_weave_cloud_is_registered(&daemon->cloud), daemon->is_connected);
  if (!daemon->is_connected) {
    wmlog(kLogger, "Daemon not connected, try iota-connect");
  }

  while (1) {
    // Process any events.
    process_queue_(daemon);

    if (!daemon->is_connected) {
      os_thread_sleep(os_msec_to_ticks(5000));
      continue;
    }

    // Run active work from the cloud.
    while (iota_weave_cloud_run_once(&daemon->cloud)) {
    }

    // Save changed settings.
    if (iota_settings_has_changes(&daemon->settings)) {
      save_settings_(daemon);
    }

    if (daemon->providers.httpc) {
      mw_iota_httpc_run_once(daemon->providers.httpc, 1000);
    }
  }
}

void iota_daemon_create_and_run(IotaDaemonBuilderCallback builder) {
  int rv = os_queue_create(&daemon_queue_, "iota_daemon_q", sizeof(DaemonEvent),
                           &daemon_queue_pool_);
  if (rv) {
    wmlog_e(kLogger, "queue creation failed: %d", rv);
    assert(false);
  }

  CreateArgs_ create_args = {.builder = builder};
  rv = os_semaphore_create(&create_args.sem, "iota_daemon_create");
  if (rv) {
    wmlog_e(kLogger, "creation semaphore failed: %d", rv);
    assert(false);
  }
  // Consume initial put.
  os_semaphore_get(&create_args.sem, OS_WAIT_FOREVER);

  rv = os_thread_create(&daemon_event_thread_, "iota_daemon",
                        daemon_event_main_, (void*)&create_args,
                        &daemon_event_thread_stack_, OS_PRIO_3);

  if (rv) {
    assert(false);
  }

  // Block for creation.
  os_semaphore_get(&create_args.sem, OS_WAIT_FOREVER);
  // Done with the creation arguments.
  os_semaphore_delete(&create_args.sem);
}

IotaDaemon* iota_daemon_create(IotaTrait** traits,
                               size_t trait_count,
                               const char* name) {
  IotaDaemon* daemon = (IotaDaemon*)IOTA_ALLOC(sizeof(IotaDaemon));
  *daemon = (IotaDaemon){
      .device = iota_device_create(traits, trait_count),
      .providers =
          (IotaProviders){
              .time = mw_iota_time_provider_create(),
              .storage = mw_iota_storage_provider_create(app_psm_hnd),
              .httpc = mw_iota_httpc_create(),
          },
  };

  // TODO(jmccullough): Read settings from somewhere.
  // Keys owners:
  //   avakulenko@google.com
  //   gene@chromium.org
  //   vitalybuka@chromium.org
  daemon->settings.oauth2_api_key = kApiKey;
  daemon->settings.oauth2_client_id = kClientId;
  daemon->settings.oauth2_client_secret = kClientSecret;

  // TODO(jmccullough): put the scratch buffer somewhere.
  uint8_t scratch_bytes[4096] = {};
  IotaBuffer scratch_buf = iota_buffer(scratch_bytes, 0, sizeof(scratch_bytes));

  IotaStatus load_status = iota_settings_load(&daemon->settings, &scratch_buf,
                                              daemon->providers.storage);
  if (!iota_status_is_success(load_status) &&
      load_status != kIotaStatusStorageNotFound) {
    fprintf(stderr, "Failed to load settings: %d\n", load_status);
  }

  daemon->cloud =
      iota_weave_cloud(&daemon->settings, daemon->device, &daemon->providers);

  return daemon;
}

static void register_callback_(IotaWeaveCloud* cloud,
                               IotaStatus status,
                               void* data) {
  RegistrationResult_* result = (RegistrationResult_*)data;

  if (!iota_status_is_success(status)) {
    wmlog(kLogger, "Registration Failed, Status=%d.", status);
  } else {
    wmlog(kLogger, "Registration Succeeded.");
  }

  result->status = status;
  os_semaphore_put(&result->sem);
}

IotaStatus iota_daemon_register(IotaDaemon* daemon,
                                const char* registration_ticket) {
  if (!daemon->is_connected) {
    wmlog_e(kLogger, "refusing to register without wifi connection");
    return kIotaStatusRegistrationFailedInit;
  }

  RegistrationResult_ result = {};
  int rv = os_semaphore_create(&result.sem, "iota_registration_sem");
  if (rv) {
    wmlog_e(kLogger, "registration semaphore creation failed: %d", rv);
    return kIotaStatusRegistrationFailedInit;
  }
  // Consume initial put.
  os_semaphore_get(&result.sem, OS_WAIT_FOREVER);

  DaemonEvent registration_event = {
      .type = kDaemonEventTypeRegister,
      .registration = {.ticket = registration_ticket,
                       .callback = register_callback_,
                       .user_data = (void*)&result}};

  os_queue_send(&daemon_queue_, &registration_event, OS_WAIT_FOREVER);

  wmlog(kLogger, "Waiting for registration");
  os_semaphore_get(&result.sem, OS_WAIT_FOREVER);
  os_semaphore_delete(&result.sem);
  return result.status;
}

void iota_daemon_set_connected(IotaDaemon* daemon, bool is_connected) {
  if (is_connected) {
    wmlog(kLogger, "Daemon connected");
  }
  daemon->is_connected = is_connected;
}
