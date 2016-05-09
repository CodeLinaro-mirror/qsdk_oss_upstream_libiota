// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/vendor/goog/traits/base.proto

#ifndef GOOG_BASE_H_
#define GOOG_BASE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "src/trait/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

// Forward declaration of main trait struct.
typedef struct GoogBase_ GoogBase;

typedef enum {
  GoogBase_ERROR_UNKNOWN = 0,
  GoogBase_ERROR_NOT_ENOUGH_BATTERY = 1,
} GoogBase_Errors;

typedef enum {
  GoogBase_MAX_ROLE_UNKNOWN = 0,
  GoogBase_MAX_ROLE_NONE = 1,
  GoogBase_MAX_ROLE_VIEWER = 2,
  GoogBase_MAX_ROLE_USER = 3,
} GoogBase_MaxRole;

/** Network object for the GoogBase trait. */
#ifndef GoogBase_Network_SIZEOF_NAME
#define GoogBase_Network_SIZEOF_NAME 512
#endif
typedef struct { char name[GoogBase_Network_SIZEOF_NAME]; } GoogBase_Network;

/** State data for the GoogBase trait. */
#ifndef GoogBase_State_SIZEOF_CONNECTION_STATUS
#define GoogBase_State_SIZEOF_CONNECTION_STATUS 512
#endif
#ifndef GoogBase_State_SIZEOF_FIRMWARE_VERSION
#define GoogBase_State_SIZEOF_FIRMWARE_VERSION 512
#endif
typedef struct {
  bool local_pairing_enabled;
  GoogBase_Network network;
  bool local_discovery_enabled;
  char connection_status[GoogBase_State_SIZEOF_CONNECTION_STATUS];
  GoogBase_MaxRole local_anonymous_access_max_role;
  char firmware_version[GoogBase_State_SIZEOF_FIRMWARE_VERSION];
} GoogBase_State;

/** Parameters struct for the UpdateDeviceInfo command. */
#ifndef GoogBase_UpdateDeviceInfo_Params_SIZEOF_LOCATION
#define GoogBase_UpdateDeviceInfo_Params_SIZEOF_LOCATION 512
#endif
#ifndef GoogBase_UpdateDeviceInfo_Params_SIZEOF_NAME
#define GoogBase_UpdateDeviceInfo_Params_SIZEOF_NAME 512
#endif
#ifndef GoogBase_UpdateDeviceInfo_Params_SIZEOF_DESCRIPTION
#define GoogBase_UpdateDeviceInfo_Params_SIZEOF_DESCRIPTION 512
#endif
typedef struct {
  char location[GoogBase_UpdateDeviceInfo_Params_SIZEOF_LOCATION];
  char name[GoogBase_UpdateDeviceInfo_Params_SIZEOF_NAME];
  char description[GoogBase_UpdateDeviceInfo_Params_SIZEOF_DESCRIPTION];
} GoogBase_UpdateDeviceInfo_Params;

/** Results struct for the UpdateDeviceInfo command. */
typedef struct {
  char _empty;  // No fields.
} GoogBase_UpdateDeviceInfo_Results;

/** Callback for the UpdateDeviceInfo command. */
typedef IotaStatus (*GoogBase_UpdateDeviceInfo_Handler)(
    GoogBase* self,
    GoogBase_UpdateDeviceInfo_Params* params,
    GoogBase_UpdateDeviceInfo_Results* result,
    GoogBase_Errors* errors,
    void* user_data);

/** Parameters struct for the Identify command. */
typedef struct {
  char _empty;  // No fields.
} GoogBase_Identify_Params;

/** Results struct for the Identify command. */
typedef struct {
  char _empty;  // No fields.
} GoogBase_Identify_Results;

/** Callback for the Identify command. */
typedef IotaStatus (*GoogBase_Identify_Handler)(
    GoogBase* self,
    GoogBase_Identify_Params* params,
    GoogBase_Identify_Results* result,
    GoogBase_Errors* errors,
    void* user_data);

/** Parameters struct for the UpdateBaseConfiguration command. */
typedef struct {
  bool local_pairing_enabled;
  GoogBase_MaxRole local_anonymous_access_max_role;
  bool local_discovery_enabled;
} GoogBase_UpdateBaseConfiguration_Params;

/** Results struct for the UpdateBaseConfiguration command. */
typedef struct {
  char _empty;  // No fields.
} GoogBase_UpdateBaseConfiguration_Results;

/** Callback for the UpdateBaseConfiguration command. */
typedef IotaStatus (*GoogBase_UpdateBaseConfiguration_Handler)(
    GoogBase* self,
    GoogBase_UpdateBaseConfiguration_Params* params,
    GoogBase_UpdateBaseConfiguration_Results* result,
    GoogBase_Errors* errors,
    void* user_data);

/** Parameters struct for the Reboot command. */
typedef struct {
  char _empty;  // No fields.
} GoogBase_Reboot_Params;

/** Results struct for the Reboot command. */
typedef struct {
  char _empty;  // No fields.
} GoogBase_Reboot_Results;

/** Callback for the Reboot command. */
typedef IotaStatus (*GoogBase_Reboot_Handler)(GoogBase* self,
                                              GoogBase_Reboot_Params* params,
                                              GoogBase_Reboot_Results* result,
                                              GoogBase_Errors* errors,
                                              void* user_data);

typedef struct {
  GoogBase_UpdateDeviceInfo_Handler update_device_info;
  GoogBase_Identify_Handler identify;
  GoogBase_UpdateBaseConfiguration_Handler update_base_configuration;
  GoogBase_Reboot_Handler reboot;
} GoogBase_Handlers;

/** Allocate and initialize a new GoogBase trait. */
GoogBase* GoogBase_create(const char* name, void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void GoogBase_set_callbacks(GoogBase* self, GoogBase_Handlers handlers);

/** Teardown and deallocate a GoogBase trait. */
void GoogBase_destroy(GoogBase* self);

/** Dispatch a command targeted at this GoogBase trait. */
IotaStatus GoogBase_dispatch(GoogBase* self,
                             IotaTraitCommandContext* command_context,
                             IotaBuffer* result);

/** Set the current state of this GoogBase trait. */
void GoogBase_set_state(GoogBase* self, GoogBase_State state);

/** JSON Schema descriptor for the GoogBase trait. */
extern const char kGoogBase_JsonSchema[];

#ifdef __cplusplus
}
#endif

#endif  // GOOG_BASE_H_