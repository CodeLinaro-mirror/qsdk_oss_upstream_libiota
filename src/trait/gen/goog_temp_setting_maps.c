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
// SOURCE: gwv/goog/traits/temp_setting.proto

#include "include/iota/trait/gen/goog_temp_setting_maps.h"

void GoogTempSetting_SetConfig_Params_Map_on_change_(
    GoogTempSetting_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogTempSetting_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempSetting_SetConfig_Params_Map* self =
      (const GoogTempSetting_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_degrees_celsius) {
    pair = iota_json_object_pair("degreesCelsius",
                                 iota_json_float(self->data_.degrees_celsius));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogTempSetting_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogTempSetting_SetConfig_Params_Map* self =
      (GoogTempSetting_SetConfig_Params_Map*)data;

  IotaField config_params_table[] = {
      iota_field_float("degreesCelsius", &self->data_.degrees_celsius,
                       kIotaFieldOptional, -FLT_MAX, FLT_MAX),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_degrees_celsius = true;
  }

  return status;
}

IotaStatus GoogTempSetting_SetConfig_Params_Map_to_json(
    GoogTempSetting_SetConfig_Params_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogTempSetting_SetConfig_Params_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogTempSetting_SetConfig_Params_Map_update_from_json(
    GoogTempSetting_SetConfig_Params_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogTempSetting_SetConfig_Params_Map_json_decode_callback(
      &json_context, 0, self);
}

void GoogTempSetting_SetConfig_Params_Map_set_degrees_celsius_(
    GoogTempSetting_SetConfig_Params_Map* self,
    const float value) {
  bool did_change = (!self->data_.has_degrees_celsius ||
                     self->data_.degrees_celsius != value);
  if (did_change) {
    self->data_.has_degrees_celsius = 1;
    self->data_.degrees_celsius = value;
    GoogTempSetting_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogTempSetting_SetConfig_Params_Map_del_degrees_celsius_(
    GoogTempSetting_SetConfig_Params_Map* self) {
  if (!self->data_.has_degrees_celsius) {
    return;
  }

  self->data_.has_degrees_celsius = 0;
  self->data_.degrees_celsius = (float)0;
  GoogTempSetting_SetConfig_Params_Map_on_change_(self);
}

void GoogTempSetting_SetConfig_Params_Map_init(
    GoogTempSetting_SetConfig_Params_Map* self,
    GoogTempSetting_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogTempSetting_SetConfig_Params_Map){
      .data_ = (GoogTempSetting_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_degrees_celsius_ =
          GoogTempSetting_SetConfig_Params_Map_set_degrees_celsius_,
      .del_degrees_celsius_ =
          GoogTempSetting_SetConfig_Params_Map_del_degrees_celsius_,
  };
}

void GoogTempSetting_SetConfig_Results_Map_on_change_(
    GoogTempSetting_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogTempSetting_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogTempSetting_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogTempSetting_SetConfig_Results_Map_to_json(
    GoogTempSetting_SetConfig_Results_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogTempSetting_SetConfig_Results_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogTempSetting_SetConfig_Results_Map_update_from_json(
    GoogTempSetting_SetConfig_Results_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogTempSetting_SetConfig_Results_Map_json_decode_callback(
      &json_context, 0, self);
}

void GoogTempSetting_SetConfig_Results_Map_init(
    GoogTempSetting_SetConfig_Results_Map* self,
    GoogTempSetting_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogTempSetting_SetConfig_Results_Map){
      .data_ = (GoogTempSetting_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogTempSetting_State_Map_on_change_(GoogTempSetting_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogTempSetting_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempSetting_State_Map* self =
      (const GoogTempSetting_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_degrees_celsius) {
    pair = iota_json_object_pair("degreesCelsius",
                                 iota_json_float(self->data_.degrees_celsius));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_minimum_degrees_celsius) {
    pair = iota_json_object_pair(
        "minimumDegreesCelsius",
        iota_json_float(self->data_.minimum_degrees_celsius));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_maximum_degrees_celsius) {
    pair = iota_json_object_pair(
        "maximumDegreesCelsius",
        iota_json_float(self->data_.maximum_degrees_celsius));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogTempSetting_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogTempSetting_State_Map* self = (GoogTempSetting_State_Map*)data;

  IotaField config_params_table[] = {
      iota_field_float("degreesCelsius", &self->data_.degrees_celsius,
                       kIotaFieldRequired, -FLT_MAX, FLT_MAX),

      iota_field_float("minimumDegreesCelsius",
                       &self->data_.minimum_degrees_celsius, kIotaFieldOptional,
                       -FLT_MAX, FLT_MAX),

      iota_field_float("maximumDegreesCelsius",
                       &self->data_.maximum_degrees_celsius, kIotaFieldOptional,
                       -FLT_MAX, FLT_MAX),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_degrees_celsius = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_minimum_degrees_celsius = true;
  }
  if (config_params_table[2].is_present) {
    self->data_.has_maximum_degrees_celsius = true;
  }

  return status;
}

IotaStatus GoogTempSetting_State_Map_to_json(GoogTempSetting_State_Map* self,
                                             IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogTempSetting_State_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogTempSetting_State_Map_update_from_json(
    GoogTempSetting_State_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogTempSetting_State_Map_json_decode_callback(&json_context, 0, self);
}

void GoogTempSetting_State_Map_set_degrees_celsius_(
    GoogTempSetting_State_Map* self,
    const float value) {
  bool did_change = (!self->data_.has_degrees_celsius ||
                     self->data_.degrees_celsius != value);
  if (did_change) {
    self->data_.has_degrees_celsius = 1;
    self->data_.degrees_celsius = value;
    GoogTempSetting_State_Map_on_change_(self);
  }
}

void GoogTempSetting_State_Map_del_degrees_celsius_(
    GoogTempSetting_State_Map* self) {
  if (!self->data_.has_degrees_celsius) {
    return;
  }

  self->data_.has_degrees_celsius = 0;
  self->data_.degrees_celsius = (float)0;
  GoogTempSetting_State_Map_on_change_(self);
}

void GoogTempSetting_State_Map_set_minimum_degrees_celsius_(
    GoogTempSetting_State_Map* self,
    const float value) {
  bool did_change = (!self->data_.has_minimum_degrees_celsius ||
                     self->data_.minimum_degrees_celsius != value);
  if (did_change) {
    self->data_.has_minimum_degrees_celsius = 1;
    self->data_.minimum_degrees_celsius = value;
    GoogTempSetting_State_Map_on_change_(self);
  }
}

void GoogTempSetting_State_Map_del_minimum_degrees_celsius_(
    GoogTempSetting_State_Map* self) {
  if (!self->data_.has_minimum_degrees_celsius) {
    return;
  }

  self->data_.has_minimum_degrees_celsius = 0;
  self->data_.minimum_degrees_celsius = (float)0;
  GoogTempSetting_State_Map_on_change_(self);
}

void GoogTempSetting_State_Map_set_maximum_degrees_celsius_(
    GoogTempSetting_State_Map* self,
    const float value) {
  bool did_change = (!self->data_.has_maximum_degrees_celsius ||
                     self->data_.maximum_degrees_celsius != value);
  if (did_change) {
    self->data_.has_maximum_degrees_celsius = 1;
    self->data_.maximum_degrees_celsius = value;
    GoogTempSetting_State_Map_on_change_(self);
  }
}

void GoogTempSetting_State_Map_del_maximum_degrees_celsius_(
    GoogTempSetting_State_Map* self) {
  if (!self->data_.has_maximum_degrees_celsius) {
    return;
  }

  self->data_.has_maximum_degrees_celsius = 0;
  self->data_.maximum_degrees_celsius = (float)0;
  GoogTempSetting_State_Map_on_change_(self);
}

void GoogTempSetting_State_Map_init(
    GoogTempSetting_State_Map* self,
    GoogTempSetting_State_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogTempSetting_State_Map){
      .data_ = (GoogTempSetting_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_degrees_celsius_ = GoogTempSetting_State_Map_set_degrees_celsius_,
      .del_degrees_celsius_ = GoogTempSetting_State_Map_del_degrees_celsius_,
      .set_minimum_degrees_celsius_ =
          GoogTempSetting_State_Map_set_minimum_degrees_celsius_,
      .del_minimum_degrees_celsius_ =
          GoogTempSetting_State_Map_del_minimum_degrees_celsius_,
      .set_maximum_degrees_celsius_ =
          GoogTempSetting_State_Map_set_maximum_degrees_celsius_,
      .del_maximum_degrees_celsius_ =
          GoogTempSetting_State_Map_del_maximum_degrees_celsius_,
  };
}
