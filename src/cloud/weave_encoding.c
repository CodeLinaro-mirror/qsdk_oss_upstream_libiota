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

#include "src/cloud/gcm.h"
#include "src/cloud/weave_encoding.h"
#include "src/device.h"

static const char kComponentsName[] = "components";
static const char kStateName[] = "state";
static const char kTraitsName[] = "traits";

static const char kModelManifestIdName[] = "modelManifestId";
static const char kUiDeviceKind[] = "uiDeviceKind";
static const char kChannelName[] = "channel";

static const char kPatches[] = "patches";
static const char kComponent[] = "component";
static const char kStatePatch[] = "statePatch";
static const char kPatch[] = "patch";

static bool device_definition_trait_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  const IotaWeaveEncoderContext* state_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaDevice* device = state_context->cloud->device;
  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);

    // Check if this trait is already added.
    bool trait_exists = false;
    for (int j = i - 1; j >= 0; --j) {
      const IotaTrait* previous_trait = iota_device_get_trait_const(device, j);
      if (previous_trait->trait_id == trait->trait_id) {
        trait_exists = true;
        break;
      }
    }

    if (!trait_exists) {
      IotaJsonObjectPair trait_pair = iota_json_object_pair(
          iota_trait_get_trait_name(trait), iota_trait_get_schema(trait));
      if (!iota_json_object_callback_append(context, &trait_pair)) {
        return false;
      }
    }
  }
  return true;
}

static bool is_any_trait_newer_(const IotaDevice* device,
                                IotaStateVersion since) {
  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);
    if (!is_iota_state_version_before_equal(iota_trait_get_state_version(trait),
                                            since)) {
      return true;
    }
  }

  return false;
}

static bool trait_state_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  const IotaTrait* trait = (const IotaTrait*)data;

  IotaJsonObjectPair component_pair =
        iota_json_object_pair(kComponent, iota_json_string(iota_trait_get_name(trait)));

  if (!iota_json_object_callback_append(context, &component_pair)) {
    return false;
  }

  IotaJsonValue state;
  if (!iota_trait_encode_state(trait, &state)) {
    return false;
  }

  IotaJsonObjectPair trait_state_data[] = {
      iota_json_object_pair(iota_trait_get_trait_name(trait), state),
  };

  IotaJsonObjectPair patch_pair = iota_json_object_pair(
      kPatch, iota_json_object_value(iota_json_object(
                  trait_state_data,
                  iota_json_object_pair_count(sizeof(trait_state_data)))));
  if (!iota_json_object_callback_append(context, &patch_pair)) {
    return false;
  }

  return true;
}

static bool command_state_patch_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  IotaJsonObjectPair patches = iota_json_object_pair(
      kStatePatch, iota_weave_cloud_full_device_state_value_(data));
  if (!iota_json_object_callback_append(context, &patches)) {
    return false;
  }

  return true;
}

static bool patch_state_component_callback_(IotaJsonArrayCallbackContext* context,
                                            const void* data) {
  const IotaWeaveEncoderContext* state_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaDevice* device = state_context->cloud->device;

  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);
    if (state_context->partial &&
        is_iota_state_version_before_equal(iota_trait_get_state_version(trait),
                                           state_context->since)) {
      continue;
    }

    IotaJsonValue value = iota_json_object_callback(
        trait_state_callback_, (const void *) trait);

    if (!iota_json_array_callback_append(context, &value)) {
      return false;
    }
  }
  return true;
}

static bool component_callback_(IotaJsonObjectCallbackContext* context,
                                const void* data) {
  const IotaWeaveEncoderContext* state_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaDevice* device = state_context->cloud->device;

  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);
    if (state_context->partial &&
        is_iota_state_version_before_equal(iota_trait_get_state_version(trait),
                                           state_context->since)) {
      continue;
    }

    IotaJsonValue trait_names[] = {
        iota_json_string(iota_trait_get_trait_name(trait))};

    IotaJsonValue state;
    if (!iota_trait_encode_state(trait, &state)) {
      return false;
    }

    IotaJsonObjectPair trait_state_data[] = {
        iota_json_object_pair(iota_trait_get_trait_name(trait), state),
    };

    IotaJsonObjectPair component_data[] = {
        iota_json_object_pair(
            kTraitsName,
            iota_json_array(trait_names,
                            iota_json_array_count(sizeof(trait_names)))),
        iota_json_object_pair(
            kStateName, iota_json_object_value(iota_json_object(
                            trait_state_data, iota_json_object_pair_count(
                                                  sizeof(trait_state_data))))),
    };

    IotaJsonObjectPair component_pair = iota_json_object_pair(
        iota_trait_get_name(trait),
        iota_json_object_value(iota_json_object(
            component_data,
            iota_json_object_pair_count(sizeof(component_data)))));

    if (!iota_json_object_callback_append(context, &component_pair)) {
      return false;
    }
  }
  return true;
}

static bool device_channel_callback_(IotaJsonObjectCallbackContext* context,
                                     const void* data) {
  const IotaWeaveEncoderContext* encoder_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaWeaveCloudDeviceStateMachine* device_fsm =
      &encoder_context->cloud->device_fsm;

  if (device_fsm->device_channel_type == kIotaWeaveCloudDeviceChannelTypeGcm) {
    const IotaSettings* settings = encoder_context->cloud->settings;
    IotaJsonObjectPair channel_gcm_type = iota_json_object_pair(
        kChannelSupportedTypeName, iota_json_string(kChannelSupportedTypeGcm));
    IotaJsonObjectPair channel_gcm_registration_id =
        iota_json_object_pair(kGcmRegistrationIdName,
                              iota_json_string(settings->gcm_registration_id));
    IotaJsonObjectPair channel_gcm_sender_id =
        iota_json_object_pair(kGcmSenderIdName, iota_json_string(kGcmSenderId));
    return iota_json_object_callback_append(context, &channel_gcm_type) &&
           iota_json_object_callback_append(context,
                                            &channel_gcm_registration_id) &&
           iota_json_object_callback_append(context, &channel_gcm_sender_id);
  }

  IotaJsonObjectPair channel_pull_type = iota_json_object_pair(
      kChannelSupportedTypeName, iota_json_string(kChannelSupportedTypePull));
  return iota_json_object_callback_append(context, &channel_pull_type);
}

static bool patch_state_callback_(IotaJsonObjectCallbackContext* context,
                                        const void* data) {
  IotaJsonObjectPair patches = iota_json_object_pair(
      kPatches, iota_json_array_callback(patch_state_component_callback_, data));

  if (!iota_json_object_callback_append(context, &patches)) {
    return false;
  }

  return true;
}

static bool device_definition_callback_(IotaJsonObjectCallbackContext* context,
                                        const void* data) {
  const IotaWeaveEncoderContext* encoder_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaDevice* device = encoder_context->cloud->device;
  const IotaWeaveCloudDeviceStateMachine* device_fsm =
      &encoder_context->cloud->device_fsm;

  if (!encoder_context->partial) {
    IotaJsonObjectPair traits = iota_json_object_pair(
        kTraitsName,
        iota_json_object_callback(device_definition_trait_callback_, data));
    if (!iota_json_object_callback_append(context, &traits)) {
      return false;
    }
  }

  if (!encoder_context->partial ||
      is_any_trait_newer_(device, encoder_context->since)) {
    IotaJsonObjectPair components = iota_json_object_pair(
        kComponentsName, iota_json_object_callback(component_callback_, data));
    if (!iota_json_object_callback_append(context, &components)) {
      return false;
    }
  }

  if (!encoder_context->partial) {
    IotaJsonObjectPair model_manifest_id = iota_json_object_pair(
        kModelManifestIdName, iota_json_string(device->model_manifest_id));
    if (!iota_json_object_callback_append(context, &model_manifest_id)) {
      return false;
    }
  }

  if (!encoder_context->partial) {
    IotaJsonObjectPair ui_device_kind = iota_json_object_pair(
        kUiDeviceKind, iota_json_string(iota_device_get_kind_name(device)));
    if (!iota_json_object_callback_append(context, &ui_device_kind)) {
      return false;
    }
  }

  if (!encoder_context->partial ||
      !is_iota_state_version_before_equal(
          device_fsm->device_channel_state_version, encoder_context->since)) {
    IotaJsonObjectPair channel = iota_json_object_pair(
        kChannelName,
        iota_json_object_callback(device_channel_callback_, data));
    if (!iota_json_object_callback_append(context, &channel)) {
      return false;
    }
  }

  return true;
}

IotaJsonValue iota_weave_cloud_full_device_state_value_(
    const IotaWeaveEncoderContext* context) {
  return iota_json_object_callback(component_callback_, (const void*)context);
}

IotaJsonValue iota_weave_cloud_device_definition_value_(
    const IotaWeaveEncoderContext* context) {
  return iota_json_object_callback(device_definition_callback_,
                                   (const void*)context);
}

IotaJsonValue iota_weave_cloud_command_state_patch_value_(
    const IotaWeaveEncoderContext* context) {
  return iota_json_object_callback(command_state_patch_callback_,
                                   (const void*)context);
}

IotaJsonValue iota_weave_cloud_device_patch_state_value_(
    const IotaWeaveEncoderContext* context) {
  return iota_json_object_callback(patch_state_callback_,
                                   (const void*)context);
}
