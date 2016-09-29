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
// SOURCE: gwv/goog/traits/temp_units_setting.proto

#include "include/iota/trait/gen/goog_temp_units_setting_maps.h"

void GoogTempUnitsSetting_SetConfig_Params_Map_on_change_(
    GoogTempUnitsSetting_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogTempUnitsSetting_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempUnitsSetting_SetConfig_Params_Map* self =
      (const GoogTempUnitsSetting_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_units) {
    pair = iota_json_object_pair(
        "units",
        iota_json_string(GoogTempUnitsSetting_TemperatureUnits_value_to_str(
            self->data_.units)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogTempUnitsSetting_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogTempUnitsSetting_SetConfig_Params_Map* self =
      (GoogTempUnitsSetting_SetConfig_Params_Map*)data;

  IotaField config_params_table[] = {
      iota_field_enum(
          "units", (int*)(&self->data_.units), kIotaFieldOptional,
          (EnumParserCallback)
              GoogTempUnitsSetting_TemperatureUnits_buffer_to_value),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_units = true;
  }

  return status;
}

IotaStatus GoogTempUnitsSetting_SetConfig_Params_Map_to_json(
    GoogTempUnitsSetting_SetConfig_Params_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogTempUnitsSetting_SetConfig_Params_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogTempUnitsSetting_SetConfig_Params_Map_update_from_json(
    GoogTempUnitsSetting_SetConfig_Params_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogTempUnitsSetting_SetConfig_Params_Map_json_decode_callback(
      &json_context, 0, self);
}

void GoogTempUnitsSetting_SetConfig_Params_Map_set_units_(
    GoogTempUnitsSetting_SetConfig_Params_Map* self,
    const GoogTempUnitsSetting_TemperatureUnits value) {
  bool did_change = (!self->data_.has_units || self->data_.units != value);
  if (did_change) {
    self->data_.has_units = 1;
    self->data_.units = value;
    GoogTempUnitsSetting_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogTempUnitsSetting_SetConfig_Params_Map_del_units_(
    GoogTempUnitsSetting_SetConfig_Params_Map* self) {
  if (!self->data_.has_units) {
    return;
  }

  self->data_.has_units = 0;
  self->data_.units = (GoogTempUnitsSetting_TemperatureUnits)0;
  GoogTempUnitsSetting_SetConfig_Params_Map_on_change_(self);
}

void GoogTempUnitsSetting_SetConfig_Params_Map_init(
    GoogTempUnitsSetting_SetConfig_Params_Map* self,
    GoogTempUnitsSetting_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogTempUnitsSetting_SetConfig_Params_Map){
      .data_ = (GoogTempUnitsSetting_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_units_ = GoogTempUnitsSetting_SetConfig_Params_Map_set_units_,
      .del_units_ = GoogTempUnitsSetting_SetConfig_Params_Map_del_units_,
  };
}

void GoogTempUnitsSetting_SetConfig_Results_Map_on_change_(
    GoogTempUnitsSetting_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogTempUnitsSetting_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogTempUnitsSetting_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogTempUnitsSetting_SetConfig_Results_Map_to_json(
    GoogTempUnitsSetting_SetConfig_Results_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogTempUnitsSetting_SetConfig_Results_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogTempUnitsSetting_SetConfig_Results_Map_update_from_json(
    GoogTempUnitsSetting_SetConfig_Results_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogTempUnitsSetting_SetConfig_Results_Map_json_decode_callback(
      &json_context, 0, self);
}

void GoogTempUnitsSetting_SetConfig_Results_Map_init(
    GoogTempUnitsSetting_SetConfig_Results_Map* self,
    GoogTempUnitsSetting_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogTempUnitsSetting_SetConfig_Results_Map){
      .data_ = (GoogTempUnitsSetting_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogTempUnitsSetting_State_Map_on_change_(
    GoogTempUnitsSetting_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogTempUnitsSetting_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogTempUnitsSetting_State_Map* self =
      (const GoogTempUnitsSetting_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_units) {
    pair = iota_json_object_pair(
        "units",
        iota_json_string(GoogTempUnitsSetting_TemperatureUnits_value_to_str(
            self->data_.units)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogTempUnitsSetting_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogTempUnitsSetting_State_Map* self = (GoogTempUnitsSetting_State_Map*)data;

  IotaField config_params_table[] = {
      iota_field_enum(
          "units", (int*)(&self->data_.units), kIotaFieldRequired,
          (EnumParserCallback)
              GoogTempUnitsSetting_TemperatureUnits_buffer_to_value),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_units = true;
  }

  return status;
}

IotaStatus GoogTempUnitsSetting_State_Map_to_json(
    GoogTempUnitsSetting_State_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogTempUnitsSetting_State_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogTempUnitsSetting_State_Map_update_from_json(
    GoogTempUnitsSetting_State_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogTempUnitsSetting_State_Map_json_decode_callback(&json_context, 0,
                                                             self);
}

void GoogTempUnitsSetting_State_Map_set_units_(
    GoogTempUnitsSetting_State_Map* self,
    const GoogTempUnitsSetting_TemperatureUnits value) {
  bool did_change = (!self->data_.has_units || self->data_.units != value);
  if (did_change) {
    self->data_.has_units = 1;
    self->data_.units = value;
    GoogTempUnitsSetting_State_Map_on_change_(self);
  }
}

void GoogTempUnitsSetting_State_Map_del_units_(
    GoogTempUnitsSetting_State_Map* self) {
  if (!self->data_.has_units) {
    return;
  }

  self->data_.has_units = 0;
  self->data_.units = (GoogTempUnitsSetting_TemperatureUnits)0;
  GoogTempUnitsSetting_State_Map_on_change_(self);
}

void GoogTempUnitsSetting_State_Map_init(
    GoogTempUnitsSetting_State_Map* self,
    GoogTempUnitsSetting_State_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogTempUnitsSetting_State_Map){
      .data_ = (GoogTempUnitsSetting_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_units_ = GoogTempUnitsSetting_State_Map_set_units_,
      .del_units_ = GoogTempUnitsSetting_State_Map_del_units_,
  };
}
