// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_CLOUD_GCM_H_
#define LIBIOTA_SRC_CLOUD_GCM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/cloud/weave.h"
#include "iota/status.h"

static const char kChannelSupportedTypeName[] = "supportedType";
static const char kChannelSupportedTypePull[] = "pull";
static const char kChannelSupportedTypeGcm[] = "gcm";
static const char kGcmRegistrationIdName[] = "gcmRegistrationId";
static const char kGcmSenderIdName[] = "gcmSenderId";

// The entity that is allowed to send notifications to the device.
static const char kGcmSenderId[] = "800881107873";

/**
 * Registers the device with GCM and stores the GCM registration ID in settings.
 */
IotaStatus iota_gcm_register(IotaWeaveCloud* cloud);

/**
 * Connects to GCM over a long-lived HTTP session to establish the notification
 * channel.
 */
IotaStatus iota_gcm_connect(IotaWeaveCloud* cloud);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_CLOUD_GCM_H_
