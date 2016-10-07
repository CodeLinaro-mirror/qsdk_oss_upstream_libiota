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

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/traits/volume_setting.proto

#include "include/iota/schema/traits/goog_volume_setting_maps.h"

#include "iota/alloc.h"
#include "iota/macro.h"

void GoogVolumeSetting_SetConfig_Params_on_change_(
    GoogVolumeSetting_SetConfig_Params* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVolumeSetting_SetConfig_Params_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogVolumeSetting_SetConfig_Params* self =
      (const GoogVolumeSetting_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_volume) {
    pair = iota_json_object_pair("volume", iota_json_int32(self->data_.volume));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_muted) {
    pair = iota_json_object_pair("muted", iota_json_boolean(self->data_.muted));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogVolumeSetting_SetConfig_Params_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogVolumeSetting_SetConfig_Params* self =
      (GoogVolumeSetting_SetConfig_Params*)data;

  IotaField config_params_table[] = {
      iota_field_integer("volume", &self->data_.volume, kIotaFieldOptional, 0,
                         100),

      iota_field_boolean("muted", &self->data_.muted, kIotaFieldOptional),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_volume = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_muted = true;
  }

  return status;
}

IotaStatus GoogVolumeSetting_SetConfig_Params_to_json(
    const GoogVolumeSetting_SetConfig_Params* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVolumeSetting_SetConfig_Params_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVolumeSetting_SetConfig_Params_update_from_json(
    GoogVolumeSetting_SetConfig_Params* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVolumeSetting_SetConfig_Params_json_decode_callback(&json_context,
                                                                 0, self);
}

void GoogVolumeSetting_SetConfig_Params_set_volume_(
    GoogVolumeSetting_SetConfig_Params* self,
    const int32_t value) {
  bool did_change = (!self->data_.has_volume || self->data_.volume != value);
  if (did_change) {
    self->data_.has_volume = 1;
    self->data_.volume = value;
    GoogVolumeSetting_SetConfig_Params_on_change_(self);
  }
}

void GoogVolumeSetting_SetConfig_Params_del_volume_(
    GoogVolumeSetting_SetConfig_Params* self) {
  if (!self->data_.has_volume) {
    return;
  }

  self->data_.has_volume = 0;
  self->data_.volume = (int32_t)0;
  GoogVolumeSetting_SetConfig_Params_on_change_(self);
}

void GoogVolumeSetting_SetConfig_Params_set_muted_(
    GoogVolumeSetting_SetConfig_Params* self,
    const bool value) {
  bool did_change = (!self->data_.has_muted || self->data_.muted != value);
  if (did_change) {
    self->data_.has_muted = 1;
    self->data_.muted = value;
    GoogVolumeSetting_SetConfig_Params_on_change_(self);
  }
}

void GoogVolumeSetting_SetConfig_Params_del_muted_(
    GoogVolumeSetting_SetConfig_Params* self) {
  if (!self->data_.has_muted) {
    return;
  }

  self->data_.has_muted = 0;
  self->data_.muted = (bool)0;
  GoogVolumeSetting_SetConfig_Params_on_change_(self);
}

GoogVolumeSetting_SetConfig_Params* GoogVolumeSetting_SetConfig_Params_create(
    GoogVolumeSetting_SetConfig_Params_OnChange on_change,
    void* on_change_data) {
  GoogVolumeSetting_SetConfig_Params* self =
      IOTA_ALLOC(sizeof(GoogVolumeSetting_SetConfig_Params));
  GoogVolumeSetting_SetConfig_Params_init(self, on_change, on_change_data);
  return self;
}

void GoogVolumeSetting_SetConfig_Params_destroy(
    GoogVolumeSetting_SetConfig_Params* self) {
  GoogVolumeSetting_SetConfig_Params_deinit(self);
  IOTA_FREE(self);
}

void GoogVolumeSetting_SetConfig_Params_init(
    GoogVolumeSetting_SetConfig_Params* self,
    GoogVolumeSetting_SetConfig_Params_OnChange on_change,
    void* on_change_data) {
  *self = (GoogVolumeSetting_SetConfig_Params){
      .data_ = (GoogVolumeSetting_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_volume_ = GoogVolumeSetting_SetConfig_Params_set_volume_,
      .del_volume_ = GoogVolumeSetting_SetConfig_Params_del_volume_,
      .set_muted_ = GoogVolumeSetting_SetConfig_Params_set_muted_,
      .del_muted_ = GoogVolumeSetting_SetConfig_Params_del_muted_,
  };
}

void GoogVolumeSetting_SetConfig_Params_deinit(
    GoogVolumeSetting_SetConfig_Params* self) {}

void GoogVolumeSetting_SetConfig_Results_on_change_(
    GoogVolumeSetting_SetConfig_Results* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVolumeSetting_SetConfig_Results_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogVolumeSetting_SetConfig_Results_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogVolumeSetting_SetConfig_Results_to_json(
    const GoogVolumeSetting_SetConfig_Results* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVolumeSetting_SetConfig_Results_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVolumeSetting_SetConfig_Results_update_from_json(
    GoogVolumeSetting_SetConfig_Results* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVolumeSetting_SetConfig_Results_json_decode_callback(&json_context,
                                                                  0, self);
}

GoogVolumeSetting_SetConfig_Results* GoogVolumeSetting_SetConfig_Results_create(
    GoogVolumeSetting_SetConfig_Results_OnChange on_change,
    void* on_change_data) {
  GoogVolumeSetting_SetConfig_Results* self =
      IOTA_ALLOC(sizeof(GoogVolumeSetting_SetConfig_Results));
  GoogVolumeSetting_SetConfig_Results_init(self, on_change, on_change_data);
  return self;
}

void GoogVolumeSetting_SetConfig_Results_destroy(
    GoogVolumeSetting_SetConfig_Results* self) {
  GoogVolumeSetting_SetConfig_Results_deinit(self);
  IOTA_FREE(self);
}

void GoogVolumeSetting_SetConfig_Results_init(
    GoogVolumeSetting_SetConfig_Results* self,
    GoogVolumeSetting_SetConfig_Results_OnChange on_change,
    void* on_change_data) {
  *self = (GoogVolumeSetting_SetConfig_Results){
      .data_ = (GoogVolumeSetting_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogVolumeSetting_SetConfig_Results_deinit(
    GoogVolumeSetting_SetConfig_Results* self) {}

void GoogVolumeSetting_State_on_change_(GoogVolumeSetting_State* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVolumeSetting_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogVolumeSetting_State* self = (const GoogVolumeSetting_State*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_volume) {
    pair = iota_json_object_pair("volume", iota_json_int32(self->data_.volume));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_muted) {
    pair = iota_json_object_pair("muted", iota_json_boolean(self->data_.muted));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogVolumeSetting_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogVolumeSetting_State* self = (GoogVolumeSetting_State*)data;

  IotaField config_params_table[] = {
      iota_field_integer("volume", &self->data_.volume, kIotaFieldRequired, 0,
                         100),

      iota_field_boolean("muted", &self->data_.muted, kIotaFieldRequired),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_volume = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_muted = true;
  }

  return status;
}

IotaStatus GoogVolumeSetting_State_to_json(const GoogVolumeSetting_State* self,
                                           IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVolumeSetting_State_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVolumeSetting_State_update_from_json(
    GoogVolumeSetting_State* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVolumeSetting_State_json_decode_callback(&json_context, 0, self);
}

void GoogVolumeSetting_State_set_volume_(GoogVolumeSetting_State* self,
                                         const int32_t value) {
  bool did_change = (!self->data_.has_volume || self->data_.volume != value);
  if (did_change) {
    self->data_.has_volume = 1;
    self->data_.volume = value;
    GoogVolumeSetting_State_on_change_(self);
  }
}

void GoogVolumeSetting_State_del_volume_(GoogVolumeSetting_State* self) {
  if (!self->data_.has_volume) {
    return;
  }

  self->data_.has_volume = 0;
  self->data_.volume = (int32_t)0;
  GoogVolumeSetting_State_on_change_(self);
}

void GoogVolumeSetting_State_set_muted_(GoogVolumeSetting_State* self,
                                        const bool value) {
  bool did_change = (!self->data_.has_muted || self->data_.muted != value);
  if (did_change) {
    self->data_.has_muted = 1;
    self->data_.muted = value;
    GoogVolumeSetting_State_on_change_(self);
  }
}

void GoogVolumeSetting_State_del_muted_(GoogVolumeSetting_State* self) {
  if (!self->data_.has_muted) {
    return;
  }

  self->data_.has_muted = 0;
  self->data_.muted = (bool)0;
  GoogVolumeSetting_State_on_change_(self);
}

GoogVolumeSetting_State* GoogVolumeSetting_State_create(
    GoogVolumeSetting_State_OnChange on_change,
    void* on_change_data) {
  GoogVolumeSetting_State* self = IOTA_ALLOC(sizeof(GoogVolumeSetting_State));
  GoogVolumeSetting_State_init(self, on_change, on_change_data);
  return self;
}

void GoogVolumeSetting_State_destroy(GoogVolumeSetting_State* self) {
  GoogVolumeSetting_State_deinit(self);
  IOTA_FREE(self);
}

void GoogVolumeSetting_State_init(GoogVolumeSetting_State* self,
                                  GoogVolumeSetting_State_OnChange on_change,
                                  void* on_change_data) {
  *self = (GoogVolumeSetting_State){
      .data_ = (GoogVolumeSetting_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_volume_ = GoogVolumeSetting_State_set_volume_,
      .del_volume_ = GoogVolumeSetting_State_del_volume_,
      .set_muted_ = GoogVolumeSetting_State_set_muted_,
      .del_muted_ = GoogVolumeSetting_State_del_muted_,
  };
}

void GoogVolumeSetting_State_deinit(GoogVolumeSetting_State* self) {}
