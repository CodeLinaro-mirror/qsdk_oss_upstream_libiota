// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_PLATFORM_COMMON_WEAVE_H_
#define LIBIOTA_PLATFORM_COMMON_WEAVE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/device.h"
#include "iota/settings.h"
#include "iota/status.h"
#include "iota/provider/httpc.h"
#include "iota/provider/time.h"

// TODO(jmccullough): Make this a setting/config/something.
static const int kIotaWeaveCloudCommandQueuePollingIntervalSeconds = 7;

typedef struct IotaWeaveCloud_ IotaWeaveCloud;

typedef void (*IotaWeaveCloudRegistrationComplete)(IotaWeaveCloud* cloud,
                                                   IotaStatus status,
                                                   void* data);
typedef enum {
  kIotaWeaveCloudStateUnknown = 0,
  kIotaWeaveCloudStateRegistrationFailed = 1,
  kIotaWeaveCloudStateRegistrationStarted = 2,
  kIotaWeaveCloudStateRegistrationFinalizing = 3,
  kIotaWeaveCloudStateRegistrationOAuth = 4,
  kIotaWeaveCloudStateRegistrationComplete = 5,
} IotaWeaveCloudState;

typedef enum {
  kIotaWeaveCloudOAuthStateUnknown = 0,
  kIotaWeaveCloudOAuthStateExpired = 1,
  kIotaWeaveCloudOAuthStatePending = 2,
  kIotaWeaveCloudOAuthStateReady = 3,
} IotaWeaveCloudOAuthState;

typedef enum {
  kIotaWeaveCloudCommandQueueFetchStateUnknown = 0,
  kIotaWeaveCloudCommandQueueFetchStatePending = 1,
  kIotaWeaveCloudCommandQueueFetchStateComplete = 2,
} IotaWeaveCloudCommandQueueFetchState;

struct IotaWeaveCloud_ {
  IotaWeaveCloudState state;
  IotaWeaveCloudOAuthState oauth_state;
  IotaWeaveCloudCommandQueueFetchState cmdq_fetch_state;
  time_t cmdq_next_poll;

  IotaSettings* settings;
  IotaDevice* device;
  IotaHttpClientProvider* httpc;
  IotaTimeProvider* time;

  IotaWeaveCloudRegistrationComplete registration_callback;
  void* registration_data;
};

/** Returns an initialized cloud weave instance. */
IotaWeaveCloud iota_weave_cloud(IotaSettings* settings,
                                IotaDevice* device,
                                IotaHttpClientProvider* httpc,
                                IotaTimeProvider* time);

/**
 * Executes the weave cloud state machine.
 *
 * If the device is not registered, no actions are taken.
 *
 * If OAuth is expired, the OAuth token is refreshed.
 *
 * If the command queue has not been fetched, it is retrieved from the server.
 */
bool iota_weave_cloud_run_once(IotaWeaveCloud* cloud);

/**
 * Initiates registration.  The non-null callback will be invoked on success or
 * failure.
 */
void iota_weave_cloud_register(IotaWeaveCloud* cloud,
                               const char* registration_token,
                               IotaWeaveCloudRegistrationComplete callback,
                               void* callback_data);

/**
 * Returns the current state of the IotaWeaveCloud.
 */
static inline IotaWeaveCloudState iota_weave_cloud_get_state(
    IotaWeaveCloud* cloud) {
  return cloud->state;
}

static inline bool iota_weave_cloud_is_registered(IotaWeaveCloud* cloud) {
  return cloud->state == kIotaWeaveCloudStateRegistrationComplete;
}

/**
 * Returns true if the device is registered and the oauth2 access token has
 * expired.
 */
bool iota_weave_cloud_is_access_expired(IotaWeaveCloud* cloud);

/**
 * Returns true if the device should poll the command queue based on the polling
 * interval and other configuration.  Predicated on the device being registered
 * and oauth being up to date.
 */
bool iota_weave_cloud_should_poll_command_queue(IotaWeaveCloud* cloud);

/**
 * Initiates an asynchronous refresh of the oauth access token.  Returns
 * kIotaStatusSuccess if the request was initiated.
 */
IotaStatus iota_weave_cloud_refresh_oauth(IotaWeaveCloud* cloud);

/**
 * Initiates an asynchronous query of the device's command queue.
 *
 * Returns kIotaStatusSuccess if the request was initiated.
 */
IotaStatus iota_weave_cloud_get_command_queue(IotaWeaveCloud* cloud);

/**
 * Populates the url_buffer and payload buffer for a registration ticket based
 * on settings and the device.
 *
 * Requires the oauth2 parameters to be populated in settings.
 */
bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer);

/**
 * Extracts the registration ticket from the result_json string.
 *
 * If successful, the registration_ticket references the result_json data.
 */
bool iota_weave_get_registration_results(const IotaConstBuffer* result_json,
                                         IotaConstBuffer* registration_ticket);

/**
 * Populates the url_buffer buffer for a registration finalize based
 * on settings and the device.
 *
 * Requires the oauth2 parameters to be populated in settings.
 */
// TODO(jmccullough): Remove payload_buffer if standardizing the signature
// doesn't help.
bool iota_weave_build_finalize_registration(
    const IotaSettings* settings,
    const IotaDevice* device,
    const IotaConstBuffer* registration_ticket,
    IotaBuffer* url_buffer,
    IotaBuffer* payload_buffer);

/**
 * Extracts the authorization code from the result_json string.
 *
 * If successful, the auth_code and device_id references the result_json data.
 */
bool iota_weave_get_finalize_results(const IotaConstBuffer* result_json,
                                     IotaConstBuffer* auth_code,
                                     IotaConstBuffer* device_id);

/**
 * Constructs the body of the initial oauth token request.
 */
bool iota_weave_build_initial_oauth_request(const IotaSettings* settings,
                                            const IotaConstBuffer* auth_code,
                                            IotaBuffer* payload_buffer);

/**
 * Extracts the access_token, expiration_time, and refresh_token from
 * result_json.
 *
 * If successful, the buffer data references the result_json data.
 */
bool iota_weave_get_initial_oauth_results(const IotaConstBuffer* result_json,
                                          IotaConstBuffer* access_token,
                                          int32_t* expires_in,
                                          IotaConstBuffer* refresh_token);

/**
 * Constructs the body of the oauth refresh request.
 */
bool iota_weave_build_refresh_oauth_request(const IotaSettings* settings,
                                            IotaBuffer* payload_buffer);

/**
 * Extracts the access_token and expiration_time from result_json.
 *
 * If successful, the buffer data references the result_json data.
 */
bool iota_weave_get_refresh_oauth_results(const IotaConstBuffer* result_json,
                                          IotaConstBuffer* access_token,
                                          int32_t* expires_in);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PLATFORM_COMMON_WEAVE_H_
