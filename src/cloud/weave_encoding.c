// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/cloud/weave_encoding.h"

static const char kComponentsName[] = "components";
static const char kStateName[] = "state";
static const char kTraitsName[] = "traits";

static const char kNotificationSupportedType[] = "supportedType";
static const char kNotificationTypePull[] = "pull";

static const char kModelManifestIdName[] = "modelManifestId";
static const char kUiDeviceKind[] = "uiDeviceKind";
static const char kChannelName[] = "channel";

static bool device_definition_trait_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  const IotaWeaveEncoderContext* state_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaDevice* device = state_context->device;
  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    // TODO(jmccullough): skip repeat trait definitions.
    const IotaTrait* trait = iota_device_get_trait_const(device, i);

    // TODO(rginda): Trait definition?
    IotaJsonObjectPair trait_pair = iota_json_object_pair(
        iota_trait_get_type_name(trait), iota_trait_get_schema(trait));
    if (!iota_json_object_callback_append(context, &trait_pair)) {
      return false;
    }
  }
  return true;
}

static bool component_callback_(IotaJsonObjectCallbackContext* context,
                                const void* data) {
  const IotaWeaveEncoderContext* state_context =
      (const IotaWeaveEncoderContext*)data;
  const IotaDevice* device = state_context->device;

  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);
    if (state_context->partial &&
        is_iota_state_version_before_equal(iota_trait_get_state_version(trait),
                                           state_context->since)) {
      continue;
    }

    IotaJsonValue trait_names[] = {
        iota_json_string(iota_trait_get_type_name(trait))};

    IotaJsonObjectPair state_data[] = {
        iota_json_object_pair(iota_trait_get_type_name(trait),
                              iota_json_object_callback(iota_trait_encode_state,
                                                        (const void*)trait)),
    };

    IotaJsonObjectPair component_data[] = {
        iota_json_object_pair(
            kTraitsName,
            iota_json_array(trait_names,
                            iota_json_array_count(sizeof(trait_names)))),
        iota_json_object_pair(
            kStateName,
            iota_json_object_value(iota_json_object(
                state_data, iota_json_object_pair_count(sizeof(state_data))))),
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

static bool device_definition_callback_(IotaJsonObjectCallbackContext* context,
                                        const void* data) {
  IotaJsonObjectPair traits = iota_json_object_pair(
      kTraitsName,
      iota_json_object_callback(device_definition_trait_callback_, data));
  IotaJsonObjectPair components = iota_json_object_pair(
      kComponentsName, iota_json_object_callback(component_callback_, data));

  // TODO(mcolagrosso): Real channel behavior.
  IotaJsonObjectPair channel_data[] = {
      iota_json_object_pair(kNotificationSupportedType,
                            iota_json_string(kNotificationTypePull)),
  };

  IotaJsonObjectPair channel = iota_json_object_pair(
      kChannelName,
      iota_json_object_value(iota_json_object(
          channel_data, iota_json_object_pair_count(sizeof(channel_data)))));

  // TODO(jmccullough): This should come from somewhere.
  IotaJsonObjectPair model_manifest_id =
      iota_json_object_pair(kModelManifestIdName, iota_json_string("AIAAA"));

  // TODO(rginda): This should come from somewhere, too.
  IotaJsonObjectPair ui_device_kind =
      iota_json_object_pair(kUiDeviceKind, iota_json_string("light"));

  return iota_json_object_callback_append(context, &traits) &&
         iota_json_object_callback_append(context, &components) &&
         iota_json_object_callback_append(context, &model_manifest_id) &&
         iota_json_object_callback_append(context, &ui_device_kind) &&
         iota_json_object_callback_append(context, &channel);
}

static bool device_state_callback_(IotaJsonObjectCallbackContext* context,
                                   const void* data) {
  IotaJsonObjectPair components = iota_json_object_pair(
      kComponentsName, iota_json_object_callback(component_callback_, data));

  return iota_json_object_callback_append(context, &components);
}

IotaJsonValue iota_weave_cloud_device_definition_value_(
    const IotaWeaveEncoderContext* context) {
  return iota_json_object_callback(device_definition_callback_,
                                   (const void*)context);
}

IotaJsonValue iota_weave_cloud_device_state_value_(
    const IotaWeaveEncoderContext* context) {
  return iota_json_object_callback(device_state_callback_,
                                   (const void*)context);
}
