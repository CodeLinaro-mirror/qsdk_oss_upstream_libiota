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
// SOURCE: gwv/goog/traits/device.proto

#include "include/iota/trait/gen/goog_device_maps.h"

void GoogDevice_SetConfig_Params_Map_on_change_(
    GoogDevice_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogDevice_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogDevice_SetConfig_Params_Map* self =
      (const GoogDevice_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_name) {
    pair = iota_json_object_pair("name", iota_json_string(self->data_.name));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_location) {
    pair = iota_json_object_pair("location",
                                 iota_json_string(self->data_.location));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_description) {
    pair = iota_json_object_pair("description",
                                 iota_json_string(self->data_.description));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogDevice_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogDevice_SetConfig_Params_Map* self =
      (GoogDevice_SetConfig_Params_Map*)data;

  IotaField config_params_table[] = {
      iota_field_string("name", &self->data_.name[0], kIotaFieldOptional,
                        sizeof(self->data_.name)),

      iota_field_string("location", &self->data_.location[0],
                        kIotaFieldOptional, sizeof(self->data_.location)),

      iota_field_string("description", &self->data_.description[0],
                        kIotaFieldOptional, sizeof(self->data_.description)),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_name = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_location = true;
  }
  if (config_params_table[2].is_present) {
    self->data_.has_description = true;
  }

  return status;
}

IotaStatus GoogDevice_SetConfig_Params_Map_to_json(
    GoogDevice_SetConfig_Params_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogDevice_SetConfig_Params_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogDevice_SetConfig_Params_Map_update_from_json(
    GoogDevice_SetConfig_Params_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogDevice_SetConfig_Params_Map_json_decode_callback(&json_context, 0,
                                                              self);
}

size_t GoogDevice_SetConfig_Params_Map_set_name_(
    GoogDevice_SetConfig_Params_Map* self,
    const char* value) {
  size_t capacity = sizeof(self->data_.name);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.name[i] != value[i]) {
      self->data_.name[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_name || did_change) {
    self->data_.has_name = 1;
    GoogDevice_SetConfig_Params_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_SetConfig_Params_Map_del_name_(
    GoogDevice_SetConfig_Params_Map* self) {
  if (!self->data_.has_name) {
    return;
  }

  self->data_.has_name = 0;
  memset(&self->data_.name, 0, sizeof(self->data_.name));
  GoogDevice_SetConfig_Params_Map_on_change_(self);
}

size_t GoogDevice_SetConfig_Params_Map_set_location_(
    GoogDevice_SetConfig_Params_Map* self,
    const char* value) {
  size_t capacity = sizeof(self->data_.location);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.location[i] != value[i]) {
      self->data_.location[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_location || did_change) {
    self->data_.has_location = 1;
    GoogDevice_SetConfig_Params_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_SetConfig_Params_Map_del_location_(
    GoogDevice_SetConfig_Params_Map* self) {
  if (!self->data_.has_location) {
    return;
  }

  self->data_.has_location = 0;
  memset(&self->data_.location, 0, sizeof(self->data_.location));
  GoogDevice_SetConfig_Params_Map_on_change_(self);
}

size_t GoogDevice_SetConfig_Params_Map_set_description_(
    GoogDevice_SetConfig_Params_Map* self,
    const char* value) {
  size_t capacity = sizeof(self->data_.description);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.description[i] != value[i]) {
      self->data_.description[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_description || did_change) {
    self->data_.has_description = 1;
    GoogDevice_SetConfig_Params_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_SetConfig_Params_Map_del_description_(
    GoogDevice_SetConfig_Params_Map* self) {
  if (!self->data_.has_description) {
    return;
  }

  self->data_.has_description = 0;
  memset(&self->data_.description, 0, sizeof(self->data_.description));
  GoogDevice_SetConfig_Params_Map_on_change_(self);
}

void GoogDevice_SetConfig_Params_Map_init(
    GoogDevice_SetConfig_Params_Map* self,
    GoogDevice_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogDevice_SetConfig_Params_Map){
      .data_ = (GoogDevice_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_name_ = GoogDevice_SetConfig_Params_Map_set_name_,
      .del_name_ = GoogDevice_SetConfig_Params_Map_del_name_,
      .set_location_ = GoogDevice_SetConfig_Params_Map_set_location_,
      .del_location_ = GoogDevice_SetConfig_Params_Map_del_location_,
      .set_description_ = GoogDevice_SetConfig_Params_Map_set_description_,
      .del_description_ = GoogDevice_SetConfig_Params_Map_del_description_,
  };
}

void GoogDevice_SetConfig_Results_Map_on_change_(
    GoogDevice_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogDevice_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogDevice_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogDevice_SetConfig_Results_Map_to_json(
    GoogDevice_SetConfig_Results_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogDevice_SetConfig_Results_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogDevice_SetConfig_Results_Map_update_from_json(
    GoogDevice_SetConfig_Results_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogDevice_SetConfig_Results_Map_json_decode_callback(&json_context, 0,
                                                               self);
}

void GoogDevice_SetConfig_Results_Map_init(
    GoogDevice_SetConfig_Results_Map* self,
    GoogDevice_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogDevice_SetConfig_Results_Map){
      .data_ = (GoogDevice_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogDevice_State_Map_on_change_(GoogDevice_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogDevice_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogDevice_State_Map* self = (const GoogDevice_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_name) {
    pair = iota_json_object_pair("name", iota_json_string(self->data_.name));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_location) {
    pair = iota_json_object_pair("location",
                                 iota_json_string(self->data_.location));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_description) {
    pair = iota_json_object_pair("description",
                                 iota_json_string(self->data_.description));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_serial_number) {
    pair = iota_json_object_pair("serialNumber",
                                 iota_json_string(self->data_.serial_number));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_hardware_id) {
    pair = iota_json_object_pair("hardwareId",
                                 iota_json_string(self->data_.hardware_id));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_firmware_version) {
    pair = iota_json_object_pair(
        "firmwareVersion", iota_json_string(self->data_.firmware_version));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogDevice_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogDevice_State_Map* self = (GoogDevice_State_Map*)data;

  IotaField config_params_table[] = {
      iota_field_string("name", &self->data_.name[0], kIotaFieldRequired,
                        sizeof(self->data_.name)),

      iota_field_string("location", &self->data_.location[0],
                        kIotaFieldOptional, sizeof(self->data_.location)),

      iota_field_string("description", &self->data_.description[0],
                        kIotaFieldRequired, sizeof(self->data_.description)),

      iota_field_string("serialNumber", &self->data_.serial_number[0],
                        kIotaFieldRequired, sizeof(self->data_.serial_number)),

      iota_field_string("hardwareId", &self->data_.hardware_id[0],
                        kIotaFieldRequired, sizeof(self->data_.hardware_id)),

      iota_field_string("firmwareVersion", &self->data_.firmware_version[0],
                        kIotaFieldRequired,
                        sizeof(self->data_.firmware_version)),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_name = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_location = true;
  }
  if (config_params_table[2].is_present) {
    self->data_.has_description = true;
  }
  if (config_params_table[3].is_present) {
    self->data_.has_serial_number = true;
  }
  if (config_params_table[4].is_present) {
    self->data_.has_hardware_id = true;
  }
  if (config_params_table[5].is_present) {
    self->data_.has_firmware_version = true;
  }

  return status;
}

IotaStatus GoogDevice_State_Map_to_json(GoogDevice_State_Map* self,
                                        IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogDevice_State_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogDevice_State_Map_update_from_json(GoogDevice_State_Map* self,
                                                 const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogDevice_State_Map_json_decode_callback(&json_context, 0, self);
}

size_t GoogDevice_State_Map_set_name_(GoogDevice_State_Map* self,
                                      const char* value) {
  size_t capacity = sizeof(self->data_.name);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.name[i] != value[i]) {
      self->data_.name[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_name || did_change) {
    self->data_.has_name = 1;
    GoogDevice_State_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_State_Map_del_name_(GoogDevice_State_Map* self) {
  if (!self->data_.has_name) {
    return;
  }

  self->data_.has_name = 0;
  memset(&self->data_.name, 0, sizeof(self->data_.name));
  GoogDevice_State_Map_on_change_(self);
}

size_t GoogDevice_State_Map_set_location_(GoogDevice_State_Map* self,
                                          const char* value) {
  size_t capacity = sizeof(self->data_.location);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.location[i] != value[i]) {
      self->data_.location[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_location || did_change) {
    self->data_.has_location = 1;
    GoogDevice_State_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_State_Map_del_location_(GoogDevice_State_Map* self) {
  if (!self->data_.has_location) {
    return;
  }

  self->data_.has_location = 0;
  memset(&self->data_.location, 0, sizeof(self->data_.location));
  GoogDevice_State_Map_on_change_(self);
}

size_t GoogDevice_State_Map_set_description_(GoogDevice_State_Map* self,
                                             const char* value) {
  size_t capacity = sizeof(self->data_.description);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.description[i] != value[i]) {
      self->data_.description[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_description || did_change) {
    self->data_.has_description = 1;
    GoogDevice_State_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_State_Map_del_description_(GoogDevice_State_Map* self) {
  if (!self->data_.has_description) {
    return;
  }

  self->data_.has_description = 0;
  memset(&self->data_.description, 0, sizeof(self->data_.description));
  GoogDevice_State_Map_on_change_(self);
}

size_t GoogDevice_State_Map_set_serial_number_(GoogDevice_State_Map* self,
                                               const char* value) {
  size_t capacity = sizeof(self->data_.serial_number);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.serial_number[i] != value[i]) {
      self->data_.serial_number[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_serial_number || did_change) {
    self->data_.has_serial_number = 1;
    GoogDevice_State_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_State_Map_del_serial_number_(GoogDevice_State_Map* self) {
  if (!self->data_.has_serial_number) {
    return;
  }

  self->data_.has_serial_number = 0;
  memset(&self->data_.serial_number, 0, sizeof(self->data_.serial_number));
  GoogDevice_State_Map_on_change_(self);
}

size_t GoogDevice_State_Map_set_hardware_id_(GoogDevice_State_Map* self,
                                             const char* value) {
  size_t capacity = sizeof(self->data_.hardware_id);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.hardware_id[i] != value[i]) {
      self->data_.hardware_id[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_hardware_id || did_change) {
    self->data_.has_hardware_id = 1;
    GoogDevice_State_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_State_Map_del_hardware_id_(GoogDevice_State_Map* self) {
  if (!self->data_.has_hardware_id) {
    return;
  }

  self->data_.has_hardware_id = 0;
  memset(&self->data_.hardware_id, 0, sizeof(self->data_.hardware_id));
  GoogDevice_State_Map_on_change_(self);
}

size_t GoogDevice_State_Map_set_firmware_version_(GoogDevice_State_Map* self,
                                                  const char* value) {
  size_t capacity = sizeof(self->data_.firmware_version);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.firmware_version[i] != value[i]) {
      self->data_.firmware_version[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_firmware_version || did_change) {
    self->data_.has_firmware_version = 1;
    GoogDevice_State_Map_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogDevice_State_Map_del_firmware_version_(GoogDevice_State_Map* self) {
  if (!self->data_.has_firmware_version) {
    return;
  }

  self->data_.has_firmware_version = 0;
  memset(&self->data_.firmware_version, 0,
         sizeof(self->data_.firmware_version));
  GoogDevice_State_Map_on_change_(self);
}

void GoogDevice_State_Map_init(GoogDevice_State_Map* self,
                               GoogDevice_State_Map_OnChange on_change,
                               void* on_change_data) {
  *self = (GoogDevice_State_Map){
      .data_ = (GoogDevice_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_name_ = GoogDevice_State_Map_set_name_,
      .del_name_ = GoogDevice_State_Map_del_name_,
      .set_location_ = GoogDevice_State_Map_set_location_,
      .del_location_ = GoogDevice_State_Map_del_location_,
      .set_description_ = GoogDevice_State_Map_set_description_,
      .del_description_ = GoogDevice_State_Map_del_description_,
      .set_serial_number_ = GoogDevice_State_Map_set_serial_number_,
      .del_serial_number_ = GoogDevice_State_Map_del_serial_number_,
      .set_hardware_id_ = GoogDevice_State_Map_set_hardware_id_,
      .del_hardware_id_ = GoogDevice_State_Map_del_hardware_id_,
      .set_firmware_version_ = GoogDevice_State_Map_set_firmware_version_,
      .del_firmware_version_ = GoogDevice_State_Map_del_firmware_version_,
  };
}
