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
// SOURCE: gwv/goog/traits/on_off.proto

#include "include/iota/trait/gen/goog_on_off_maps.h"

void GoogOnOff_SetConfig_Params_Map_on_change_(
    GoogOnOff_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogOnOff_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogOnOff_SetConfig_Params_Map* self =
      (const GoogOnOff_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_state) {
    pair = iota_json_object_pair(
        "state",
        iota_json_string(GoogOnOff_OnOffState_value_to_str(self->data_.state)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogOnOff_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogOnOff_SetConfig_Params_Map* self = (GoogOnOff_SetConfig_Params_Map*)data;

  IotaField config_params_table[] = {
      iota_field_enum("state", (int*)(&self->data_.state), kIotaFieldOptional,
                      (EnumParserCallback)GoogOnOff_OnOffState_buffer_to_value),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_state = true;
  }

  return status;
}

IotaStatus GoogOnOff_SetConfig_Params_Map_to_json(
    GoogOnOff_SetConfig_Params_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogOnOff_SetConfig_Params_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogOnOff_SetConfig_Params_Map_update_from_json(
    GoogOnOff_SetConfig_Params_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogOnOff_SetConfig_Params_Map_json_decode_callback(&json_context, 0,
                                                             self);
}

void GoogOnOff_SetConfig_Params_Map_set_state_(
    GoogOnOff_SetConfig_Params_Map* self,
    const GoogOnOff_OnOffState value) {
  bool did_change = (!self->data_.has_state || self->data_.state != value);
  if (did_change) {
    self->data_.has_state = 1;
    self->data_.state = value;
    GoogOnOff_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogOnOff_SetConfig_Params_Map_del_state_(
    GoogOnOff_SetConfig_Params_Map* self) {
  if (!self->data_.has_state) {
    return;
  }

  self->data_.has_state = 0;
  self->data_.state = (GoogOnOff_OnOffState)0;
  GoogOnOff_SetConfig_Params_Map_on_change_(self);
}

void GoogOnOff_SetConfig_Params_Map_init(
    GoogOnOff_SetConfig_Params_Map* self,
    GoogOnOff_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogOnOff_SetConfig_Params_Map){
      .data_ = (GoogOnOff_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_state_ = GoogOnOff_SetConfig_Params_Map_set_state_,
      .del_state_ = GoogOnOff_SetConfig_Params_Map_del_state_,
  };
}

void GoogOnOff_SetConfig_Results_Map_on_change_(
    GoogOnOff_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogOnOff_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogOnOff_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogOnOff_SetConfig_Results_Map_to_json(
    GoogOnOff_SetConfig_Results_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogOnOff_SetConfig_Results_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogOnOff_SetConfig_Results_Map_update_from_json(
    GoogOnOff_SetConfig_Results_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogOnOff_SetConfig_Results_Map_json_decode_callback(&json_context, 0,
                                                              self);
}

void GoogOnOff_SetConfig_Results_Map_init(
    GoogOnOff_SetConfig_Results_Map* self,
    GoogOnOff_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogOnOff_SetConfig_Results_Map){
      .data_ = (GoogOnOff_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogOnOff_State_Map_on_change_(GoogOnOff_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogOnOff_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogOnOff_State_Map* self = (const GoogOnOff_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_state) {
    pair = iota_json_object_pair(
        "state",
        iota_json_string(GoogOnOff_OnOffState_value_to_str(self->data_.state)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogOnOff_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogOnOff_State_Map* self = (GoogOnOff_State_Map*)data;

  IotaField config_params_table[] = {
      iota_field_enum("state", (int*)(&self->data_.state), kIotaFieldRequired,
                      (EnumParserCallback)GoogOnOff_OnOffState_buffer_to_value),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_state = true;
  }

  return status;
}

IotaStatus GoogOnOff_State_Map_to_json(GoogOnOff_State_Map* self,
                                       IotaBuffer* result) {
  IotaJsonValue json_value =
      iota_json_object_callback(GoogOnOff_State_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogOnOff_State_Map_update_from_json(GoogOnOff_State_Map* self,
                                                const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogOnOff_State_Map_json_decode_callback(&json_context, 0, self);
}

void GoogOnOff_State_Map_set_state_(GoogOnOff_State_Map* self,
                                    const GoogOnOff_OnOffState value) {
  bool did_change = (!self->data_.has_state || self->data_.state != value);
  if (did_change) {
    self->data_.has_state = 1;
    self->data_.state = value;
    GoogOnOff_State_Map_on_change_(self);
  }
}

void GoogOnOff_State_Map_del_state_(GoogOnOff_State_Map* self) {
  if (!self->data_.has_state) {
    return;
  }

  self->data_.has_state = 0;
  self->data_.state = (GoogOnOff_OnOffState)0;
  GoogOnOff_State_Map_on_change_(self);
}

void GoogOnOff_State_Map_init(GoogOnOff_State_Map* self,
                              GoogOnOff_State_Map_OnChange on_change,
                              void* on_change_data) {
  *self = (GoogOnOff_State_Map){
      .data_ = (GoogOnOff_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_state_ = GoogOnOff_State_Map_set_state_,
      .del_state_ = GoogOnOff_State_Map_del_state_,
  };
}
