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
// SOURCE: gwv/goog/traits/video_inputs.proto

#include "include/iota/schema/traits/goog_video_inputs_maps.h"

#include "iota/alloc.h"
#include "iota/macro.h"

void GoogVideoInputs_InputConfig_on_change_(GoogVideoInputs_InputConfig* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVideoInputs_InputConfig_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogVideoInputs_InputConfig* self =
      (const GoogVideoInputs_InputConfig*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_array_index) {
    pair = iota_json_object_pair("arrayIndex",
                                 iota_json_uint32(self->data_.array_index));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_label) {
    pair = iota_json_object_pair("label", iota_json_string(self->data_.label));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogVideoInputs_InputConfig_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogVideoInputs_InputConfig* self = (GoogVideoInputs_InputConfig*)data;

  IotaField config_params_table[] = {
      iota_field_unsigned_integer("arrayIndex", &self->data_.array_index,
                                  kIotaFieldRequired, 0, UINT32_MAX),

      iota_field_string("label", &self->data_.label[0], kIotaFieldOptional,
                        sizeof(self->data_.label)),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_array_index = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_label = true;
  }

  return status;
}

IotaStatus GoogVideoInputs_InputConfig_to_json(
    const GoogVideoInputs_InputConfig* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVideoInputs_InputConfig_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVideoInputs_InputConfig_update_from_json(
    GoogVideoInputs_InputConfig* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVideoInputs_InputConfig_json_decode_callback(&json_context, 0,
                                                          self);
}

void GoogVideoInputs_InputConfig_set_array_index_(
    GoogVideoInputs_InputConfig* self,
    const uint32_t value) {
  bool did_change =
      (!self->data_.has_array_index || self->data_.array_index != value);
  if (did_change) {
    self->data_.has_array_index = 1;
    self->data_.array_index = value;
    GoogVideoInputs_InputConfig_on_change_(self);
  }
}

void GoogVideoInputs_InputConfig_del_array_index_(
    GoogVideoInputs_InputConfig* self) {
  if (!self->data_.has_array_index) {
    return;
  }

  self->data_.has_array_index = 0;
  self->data_.array_index = (uint32_t)0;
  GoogVideoInputs_InputConfig_on_change_(self);
}

size_t GoogVideoInputs_InputConfig_set_label_(GoogVideoInputs_InputConfig* self,
                                              const char* value) {
  size_t capacity = sizeof(self->data_.label);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.label[i] != value[i]) {
      self->data_.label[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_label || did_change) {
    self->data_.has_label = 1;
    GoogVideoInputs_InputConfig_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogVideoInputs_InputConfig_del_label_(GoogVideoInputs_InputConfig* self) {
  if (!self->data_.has_label) {
    return;
  }

  self->data_.has_label = 0;
  memset(&self->data_.label, 0, sizeof(self->data_.label));
  GoogVideoInputs_InputConfig_on_change_(self);
}

GoogVideoInputs_InputConfig* GoogVideoInputs_InputConfig_create(
    GoogVideoInputs_InputConfig_OnChange on_change,
    void* on_change_data) {
  GoogVideoInputs_InputConfig* self =
      IOTA_ALLOC(sizeof(GoogVideoInputs_InputConfig));
  GoogVideoInputs_InputConfig_init(self, on_change, on_change_data);
  return self;
}

void GoogVideoInputs_InputConfig_destroy(GoogVideoInputs_InputConfig* self) {
  GoogVideoInputs_InputConfig_deinit(self);
  IOTA_FREE(self);
}

void GoogVideoInputs_InputConfig_init(
    GoogVideoInputs_InputConfig* self,
    GoogVideoInputs_InputConfig_OnChange on_change,
    void* on_change_data) {
  *self = (GoogVideoInputs_InputConfig){
      .data_ = (GoogVideoInputs_InputConfig_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_array_index_ = GoogVideoInputs_InputConfig_set_array_index_,
      .del_array_index_ = GoogVideoInputs_InputConfig_del_array_index_,
      .set_label_ = GoogVideoInputs_InputConfig_set_label_,
      .del_label_ = GoogVideoInputs_InputConfig_del_label_,
  };
}

void GoogVideoInputs_InputConfig_deinit(GoogVideoInputs_InputConfig* self) {}

void GoogVideoInputs_InputConfig_Array_init(
    GoogVideoInputs_InputConfig_Array* self,
    GoogVideoInputs_InputConfig_Array_OnChange on_change,
    void* on_change_data) {
  self->items = NULL;
  self->count = 0;
  self->on_change_ = on_change;
  self->on_change_data_ = on_change_data;
}

void GoogVideoInputs_InputConfig_Array_on_item_change_(
    GoogVideoInputs_InputConfig* item,
    void* data) {
  GoogVideoInputs_InputConfig_Array* self =
      (GoogVideoInputs_InputConfig_Array*)data;
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

IotaStatus GoogVideoInputs_InputConfig_Array_resize(
    GoogVideoInputs_InputConfig_Array* self,
    uint32_t count) {
  if (self->count == count) {
    return kIotaStatusSuccess;
  }

  if (count == 0) {
    for (uint32_t i = 0; i < self->count; i++) {
      GoogVideoInputs_InputConfig_destroy(self->items[i]);
    }

    IOTA_FREE(self->items);
    self->count = 0;
    self->items = NULL;
  } else if (count < self->count) {
    for (uint32_t i = self->count - 1; i >= count; i--) {
      GoogVideoInputs_InputConfig_destroy(self->items[i]);
      self->items[i] = NULL;
    }
    self->count = count;
  } else {
    void* items =
        IOTA_ALLOC(count * sizeof(GoogVideoInputs_InputConfig_Array*));
    if (!items) {
      return kIotaStatusNullPointer;
    }
    memcpy(items, self->items,
           self->count * sizeof(GoogVideoInputs_InputConfig_Array*));
    IOTA_FREE(self->items);
    self->items = items;

    for (uint32_t i = self->count; i < count; i++) {
      self->items[i] = GoogVideoInputs_InputConfig_create(
          GoogVideoInputs_InputConfig_Array_on_item_change_, self);
      if (!self->items[i]) {
        return kIotaStatusNullPointer;
      }

      // Update count in this loop so that we keep an accurate track of
      // what to free in the event that IOTA_ALLOC fails on the next iteration
      // of this loop.
      self->count = i + 1;
    }
  }

  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }

  return kIotaStatusSuccess;
}
bool GoogVideoInputs_InputConfig_Array_json_encode_callback(
    IotaJsonArrayCallbackContext* context,
    const void* data) {
  const GoogVideoInputs_InputConfig_Array* self =
      (const GoogVideoInputs_InputConfig_Array*)data;
  IotaJsonValue value = {};

  for (uint32_t i = 0; i < self->count; ++i) {
    value = iota_json_object_callback(
        GoogVideoInputs_InputConfig_json_encode_callback, self->items[i]);
    if (!iota_json_array_callback_append(context, &value)) {
      return false;
    }
  }
  return true;
}

IOTA_PRAGMA_DIAG_PUSH;
#if IOTA_GCC_VER_REQ(4, 7)
IOTA_PRAGMA_DIAG_IGNORE("-Wstack-usage=");
#endif
IotaStatus GoogVideoInputs_InputConfig_Array_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    int size,
    void* data) {
  GoogVideoInputs_InputConfig_Array* self =
      (GoogVideoInputs_InputConfig_Array*)data;
  if (self->count != size) {
    GoogVideoInputs_InputConfig_Array_resize(self, size);
    if (self == NULL) {
      return kIotaStatusJsonParserFailed;
    }
  }

  IotaField config_params_table[self->count];
  for (uint32_t i = 0; i < self->count; ++i) {
    const IotaField element_callback = iota_field_decode_callback(
        "", GoogVideoInputs_InputConfig_json_decode_callback, self->items[i],
        kIotaFieldRequired);
    memcpy(&config_params_table[i], &element_callback, sizeof(IotaField));
  }

  IotaStatus status = iota_scan_json(json_context, config_params_table,
                                     self->count, parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }
  return kIotaStatusSuccess;
}
IOTA_PRAGMA_DIAG_POP;

void GoogVideoInputs_InputState_on_change_(GoogVideoInputs_InputState* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVideoInputs_InputState_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogVideoInputs_InputState* self =
      (const GoogVideoInputs_InputState*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_label) {
    pair = iota_json_object_pair("label", iota_json_string(self->data_.label));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_supports_label_writes) {
    pair = iota_json_object_pair(
        "supportsLabelWrites",
        iota_json_boolean(self->data_.supports_label_writes));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_type) {
    pair = iota_json_object_pair(
        "type", iota_json_string(
                    GoogVideoInputs_InputType_value_to_str(self->data_.type)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_type_index) {
    pair = iota_json_object_pair("typeIndex",
                                 iota_json_uint32(self->data_.type_index));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogVideoInputs_InputState_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogVideoInputs_InputState* self = (GoogVideoInputs_InputState*)data;

  IotaField config_params_table[] = {
      iota_field_string("label", &self->data_.label[0], kIotaFieldRequired,
                        sizeof(self->data_.label)),

      iota_field_boolean("supportsLabelWrites",
                         &self->data_.supports_label_writes,
                         kIotaFieldRequired),

      iota_field_enum(
          "type", (int*)(&self->data_.type), kIotaFieldRequired,
          (EnumParserCallback)GoogVideoInputs_InputType_buffer_to_value),

      iota_field_unsigned_integer("typeIndex", &self->data_.type_index,
                                  kIotaFieldRequired, 1, UINT32_MAX),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_label = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_supports_label_writes = true;
  }
  if (config_params_table[2].is_present) {
    self->data_.has_type = true;
  }
  if (config_params_table[3].is_present) {
    self->data_.has_type_index = true;
  }

  return status;
}

IotaStatus GoogVideoInputs_InputState_to_json(
    const GoogVideoInputs_InputState* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVideoInputs_InputState_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVideoInputs_InputState_update_from_json(
    GoogVideoInputs_InputState* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVideoInputs_InputState_json_decode_callback(&json_context, 0,
                                                         self);
}

size_t GoogVideoInputs_InputState_set_label_(GoogVideoInputs_InputState* self,
                                             const char* value) {
  size_t capacity = sizeof(self->data_.label);
  size_t value_len = strlen(value);
  bool did_change = false;

  // Include the trailing NULL of the new value in the comparisons to catch
  // changes from "aaa" to "aa".
  for (int i = 0; i < capacity - 1 && i <= value_len; i++) {
    if (self->data_.label[i] != value[i]) {
      self->data_.label[i] = value[i];
      did_change = true;
    }
  }

  if (!self->data_.has_label || did_change) {
    self->data_.has_label = 1;
    GoogVideoInputs_InputState_on_change_(self);
  }

  return value_len < capacity ? value_len : capacity - 1;
}

void GoogVideoInputs_InputState_del_label_(GoogVideoInputs_InputState* self) {
  if (!self->data_.has_label) {
    return;
  }

  self->data_.has_label = 0;
  memset(&self->data_.label, 0, sizeof(self->data_.label));
  GoogVideoInputs_InputState_on_change_(self);
}

void GoogVideoInputs_InputState_set_supports_label_writes_(
    GoogVideoInputs_InputState* self,
    const bool value) {
  bool did_change = (!self->data_.has_supports_label_writes ||
                     self->data_.supports_label_writes != value);
  if (did_change) {
    self->data_.has_supports_label_writes = 1;
    self->data_.supports_label_writes = value;
    GoogVideoInputs_InputState_on_change_(self);
  }
}

void GoogVideoInputs_InputState_del_supports_label_writes_(
    GoogVideoInputs_InputState* self) {
  if (!self->data_.has_supports_label_writes) {
    return;
  }

  self->data_.has_supports_label_writes = 0;
  self->data_.supports_label_writes = (bool)0;
  GoogVideoInputs_InputState_on_change_(self);
}

void GoogVideoInputs_InputState_set_type_(
    GoogVideoInputs_InputState* self,
    const GoogVideoInputs_InputType value) {
  bool did_change = (!self->data_.has_type || self->data_.type != value);
  if (did_change) {
    self->data_.has_type = 1;
    self->data_.type = value;
    GoogVideoInputs_InputState_on_change_(self);
  }
}

void GoogVideoInputs_InputState_del_type_(GoogVideoInputs_InputState* self) {
  if (!self->data_.has_type) {
    return;
  }

  self->data_.has_type = 0;
  self->data_.type = (GoogVideoInputs_InputType)0;
  GoogVideoInputs_InputState_on_change_(self);
}

void GoogVideoInputs_InputState_set_type_index_(
    GoogVideoInputs_InputState* self,
    const uint32_t value) {
  bool did_change =
      (!self->data_.has_type_index || self->data_.type_index != value);
  if (did_change) {
    self->data_.has_type_index = 1;
    self->data_.type_index = value;
    GoogVideoInputs_InputState_on_change_(self);
  }
}

void GoogVideoInputs_InputState_del_type_index_(
    GoogVideoInputs_InputState* self) {
  if (!self->data_.has_type_index) {
    return;
  }

  self->data_.has_type_index = 0;
  self->data_.type_index = (uint32_t)0;
  GoogVideoInputs_InputState_on_change_(self);
}

GoogVideoInputs_InputState* GoogVideoInputs_InputState_create(
    GoogVideoInputs_InputState_OnChange on_change,
    void* on_change_data) {
  GoogVideoInputs_InputState* self =
      IOTA_ALLOC(sizeof(GoogVideoInputs_InputState));
  GoogVideoInputs_InputState_init(self, on_change, on_change_data);
  return self;
}

void GoogVideoInputs_InputState_destroy(GoogVideoInputs_InputState* self) {
  GoogVideoInputs_InputState_deinit(self);
  IOTA_FREE(self);
}

void GoogVideoInputs_InputState_init(
    GoogVideoInputs_InputState* self,
    GoogVideoInputs_InputState_OnChange on_change,
    void* on_change_data) {
  *self = (GoogVideoInputs_InputState){
      .data_ = (GoogVideoInputs_InputState_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_label_ = GoogVideoInputs_InputState_set_label_,
      .del_label_ = GoogVideoInputs_InputState_del_label_,
      .set_supports_label_writes_ =
          GoogVideoInputs_InputState_set_supports_label_writes_,
      .del_supports_label_writes_ =
          GoogVideoInputs_InputState_del_supports_label_writes_,
      .set_type_ = GoogVideoInputs_InputState_set_type_,
      .del_type_ = GoogVideoInputs_InputState_del_type_,
      .set_type_index_ = GoogVideoInputs_InputState_set_type_index_,
      .del_type_index_ = GoogVideoInputs_InputState_del_type_index_,
  };
}

void GoogVideoInputs_InputState_deinit(GoogVideoInputs_InputState* self) {}

void GoogVideoInputs_InputState_Array_init(
    GoogVideoInputs_InputState_Array* self,
    GoogVideoInputs_InputState_Array_OnChange on_change,
    void* on_change_data) {
  self->items = NULL;
  self->count = 0;
  self->on_change_ = on_change;
  self->on_change_data_ = on_change_data;
}

void GoogVideoInputs_InputState_Array_on_item_change_(
    GoogVideoInputs_InputState* item,
    void* data) {
  GoogVideoInputs_InputState_Array* self =
      (GoogVideoInputs_InputState_Array*)data;
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

IotaStatus GoogVideoInputs_InputState_Array_resize(
    GoogVideoInputs_InputState_Array* self,
    uint32_t count) {
  if (self->count == count) {
    return kIotaStatusSuccess;
  }

  if (count == 0) {
    for (uint32_t i = 0; i < self->count; i++) {
      GoogVideoInputs_InputState_destroy(self->items[i]);
    }

    IOTA_FREE(self->items);
    self->count = 0;
    self->items = NULL;
  } else if (count < self->count) {
    for (uint32_t i = self->count - 1; i >= count; i--) {
      GoogVideoInputs_InputState_destroy(self->items[i]);
      self->items[i] = NULL;
    }
    self->count = count;
  } else {
    void* items = IOTA_ALLOC(count * sizeof(GoogVideoInputs_InputState_Array*));
    if (!items) {
      return kIotaStatusNullPointer;
    }
    memcpy(items, self->items,
           self->count * sizeof(GoogVideoInputs_InputState_Array*));
    IOTA_FREE(self->items);
    self->items = items;

    for (uint32_t i = self->count; i < count; i++) {
      self->items[i] = GoogVideoInputs_InputState_create(
          GoogVideoInputs_InputState_Array_on_item_change_, self);
      if (!self->items[i]) {
        return kIotaStatusNullPointer;
      }

      // Update count in this loop so that we keep an accurate track of
      // what to free in the event that IOTA_ALLOC fails on the next iteration
      // of this loop.
      self->count = i + 1;
    }
  }

  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }

  return kIotaStatusSuccess;
}
bool GoogVideoInputs_InputState_Array_json_encode_callback(
    IotaJsonArrayCallbackContext* context,
    const void* data) {
  const GoogVideoInputs_InputState_Array* self =
      (const GoogVideoInputs_InputState_Array*)data;
  IotaJsonValue value = {};

  for (uint32_t i = 0; i < self->count; ++i) {
    value = iota_json_object_callback(
        GoogVideoInputs_InputState_json_encode_callback, self->items[i]);
    if (!iota_json_array_callback_append(context, &value)) {
      return false;
    }
  }
  return true;
}

IOTA_PRAGMA_DIAG_PUSH;
#if IOTA_GCC_VER_REQ(4, 7)
IOTA_PRAGMA_DIAG_IGNORE("-Wstack-usage=");
#endif
IotaStatus GoogVideoInputs_InputState_Array_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    int size,
    void* data) {
  GoogVideoInputs_InputState_Array* self =
      (GoogVideoInputs_InputState_Array*)data;
  if (self->count != size) {
    GoogVideoInputs_InputState_Array_resize(self, size);
    if (self == NULL) {
      return kIotaStatusJsonParserFailed;
    }
  }

  IotaField config_params_table[self->count];
  for (uint32_t i = 0; i < self->count; ++i) {
    const IotaField element_callback = iota_field_decode_callback(
        "", GoogVideoInputs_InputState_json_decode_callback, self->items[i],
        kIotaFieldRequired);
    memcpy(&config_params_table[i], &element_callback, sizeof(IotaField));
  }

  IotaStatus status = iota_scan_json(json_context, config_params_table,
                                     self->count, parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }
  return kIotaStatusSuccess;
}
IOTA_PRAGMA_DIAG_POP;

void GoogVideoInputs_SetConfig_Params_on_change_(
    GoogVideoInputs_SetConfig_Params* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVideoInputs_SetConfig_Params_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogVideoInputs_SetConfig_Params* self =
      (const GoogVideoInputs_SetConfig_Params*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_current_input) {
    pair = iota_json_object_pair("currentInput",
                                 iota_json_uint32(self->data_.current_input));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_input_list) {
    pair = iota_json_object_pair(
        "inputList", iota_json_array_callback(
                         GoogVideoInputs_InputConfig_Array_json_encode_callback,
                         self->data_.input_list));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogVideoInputs_SetConfig_Params_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogVideoInputs_SetConfig_Params* self =
      (GoogVideoInputs_SetConfig_Params*)data;

  IotaField config_params_table[] = {
      iota_field_unsigned_integer("currentInput", &self->data_.current_input,
                                  kIotaFieldOptional, 0, UINT32_MAX),

      iota_field_array_decode_callback(
          "inputList", GoogVideoInputs_InputConfig_Array_json_decode_callback,
          self->data_.input_list, kIotaFieldOptional),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_current_input = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_input_list = true;
  }

  return status;
}

IotaStatus GoogVideoInputs_SetConfig_Params_to_json(
    const GoogVideoInputs_SetConfig_Params* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVideoInputs_SetConfig_Params_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVideoInputs_SetConfig_Params_update_from_json(
    GoogVideoInputs_SetConfig_Params* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVideoInputs_SetConfig_Params_json_decode_callback(&json_context, 0,
                                                               self);
}

void GoogVideoInputs_SetConfig_Params_set_current_input_(
    GoogVideoInputs_SetConfig_Params* self,
    const uint32_t value) {
  bool did_change =
      (!self->data_.has_current_input || self->data_.current_input != value);
  if (did_change) {
    self->data_.has_current_input = 1;
    self->data_.current_input = value;
    GoogVideoInputs_SetConfig_Params_on_change_(self);
  }
}

void GoogVideoInputs_SetConfig_Params_del_current_input_(
    GoogVideoInputs_SetConfig_Params* self) {
  if (!self->data_.has_current_input) {
    return;
  }

  self->data_.has_current_input = 0;
  self->data_.current_input = (uint32_t)0;
  GoogVideoInputs_SetConfig_Params_on_change_(self);
}

void GoogVideoInputs_SetConfig_Params_set_input_list_(
    GoogVideoInputs_SetConfig_Params* self) {
  if (!self->data_.has_input_list) {
    self->data_.has_input_list = 1;
    GoogVideoInputs_SetConfig_Params_on_change_(self);
  }
}

void GoogVideoInputs_SetConfig_Params_del_input_list_(
    GoogVideoInputs_SetConfig_Params* self) {
  if (!self->data_.has_input_list) {
    return;
  }

  self->data_.has_input_list = 0;
  for (uint32_t i = 0; i < self->data_.input_list->count; i++) {
    self->data_.store_input_list.items[i]->data_ =
        (GoogVideoInputs_InputConfig_Data){};
  }
  GoogVideoInputs_SetConfig_Params_on_change_(self);
}

void GoogVideoInputs_SetConfig_Params_on_input_list_change_(
    GoogVideoInputs_InputConfig_Array* nested_array,
    void* data) {
  GoogVideoInputs_SetConfig_Params* outer_map = data;
  outer_map->data_.has_input_list = (nested_array->count > 0);
  GoogVideoInputs_SetConfig_Params_on_change_(outer_map);
}

GoogVideoInputs_SetConfig_Params* GoogVideoInputs_SetConfig_Params_create(
    GoogVideoInputs_SetConfig_Params_OnChange on_change,
    void* on_change_data) {
  GoogVideoInputs_SetConfig_Params* self =
      IOTA_ALLOC(sizeof(GoogVideoInputs_SetConfig_Params));
  GoogVideoInputs_SetConfig_Params_init(self, on_change, on_change_data);
  return self;
}

void GoogVideoInputs_SetConfig_Params_destroy(
    GoogVideoInputs_SetConfig_Params* self) {
  GoogVideoInputs_SetConfig_Params_deinit(self);
  IOTA_FREE(self);
}

void GoogVideoInputs_SetConfig_Params_init(
    GoogVideoInputs_SetConfig_Params* self,
    GoogVideoInputs_SetConfig_Params_OnChange on_change,
    void* on_change_data) {
  *self = (GoogVideoInputs_SetConfig_Params){
      .data_ = (GoogVideoInputs_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_current_input_ = GoogVideoInputs_SetConfig_Params_set_current_input_,
      .del_current_input_ = GoogVideoInputs_SetConfig_Params_del_current_input_,
      .set_input_list_ = GoogVideoInputs_SetConfig_Params_set_input_list_,
      .del_input_list_ = GoogVideoInputs_SetConfig_Params_del_input_list_,
  };

  self->data_.input_list = &self->data_.store_input_list;
  GoogVideoInputs_InputConfig_Array_init(
      self->data_.input_list,
      GoogVideoInputs_SetConfig_Params_on_input_list_change_, self);
}

void GoogVideoInputs_SetConfig_Params_deinit(
    GoogVideoInputs_SetConfig_Params* self) {
  GoogVideoInputs_InputConfig_Array_resize(self->data_.input_list, 0);
}

void GoogVideoInputs_SetConfig_Results_on_change_(
    GoogVideoInputs_SetConfig_Results* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVideoInputs_SetConfig_Results_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogVideoInputs_SetConfig_Results_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogVideoInputs_SetConfig_Results_to_json(
    const GoogVideoInputs_SetConfig_Results* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVideoInputs_SetConfig_Results_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVideoInputs_SetConfig_Results_update_from_json(
    GoogVideoInputs_SetConfig_Results* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVideoInputs_SetConfig_Results_json_decode_callback(&json_context,
                                                                0, self);
}

GoogVideoInputs_SetConfig_Results* GoogVideoInputs_SetConfig_Results_create(
    GoogVideoInputs_SetConfig_Results_OnChange on_change,
    void* on_change_data) {
  GoogVideoInputs_SetConfig_Results* self =
      IOTA_ALLOC(sizeof(GoogVideoInputs_SetConfig_Results));
  GoogVideoInputs_SetConfig_Results_init(self, on_change, on_change_data);
  return self;
}

void GoogVideoInputs_SetConfig_Results_destroy(
    GoogVideoInputs_SetConfig_Results* self) {
  GoogVideoInputs_SetConfig_Results_deinit(self);
  IOTA_FREE(self);
}

void GoogVideoInputs_SetConfig_Results_init(
    GoogVideoInputs_SetConfig_Results* self,
    GoogVideoInputs_SetConfig_Results_OnChange on_change,
    void* on_change_data) {
  *self = (GoogVideoInputs_SetConfig_Results){
      .data_ = (GoogVideoInputs_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogVideoInputs_SetConfig_Results_deinit(
    GoogVideoInputs_SetConfig_Results* self) {}

void GoogVideoInputs_State_on_change_(GoogVideoInputs_State* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogVideoInputs_State_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogVideoInputs_State* self = (const GoogVideoInputs_State*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_current_input) {
    pair = iota_json_object_pair("currentInput",
                                 iota_json_uint32(self->data_.current_input));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_input_list) {
    pair = iota_json_object_pair(
        "inputList", iota_json_array_callback(
                         GoogVideoInputs_InputState_Array_json_encode_callback,
                         self->data_.input_list));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogVideoInputs_State_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogVideoInputs_State* self = (GoogVideoInputs_State*)data;

  IotaField config_params_table[] = {
      iota_field_unsigned_integer("currentInput", &self->data_.current_input,
                                  kIotaFieldRequired, 0, UINT32_MAX),

      iota_field_array_decode_callback(
          "inputList", GoogVideoInputs_InputState_Array_json_decode_callback,
          self->data_.input_list, kIotaFieldRequired),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_current_input = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_input_list = true;
  }

  return status;
}

IotaStatus GoogVideoInputs_State_to_json(const GoogVideoInputs_State* self,
                                         IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogVideoInputs_State_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogVideoInputs_State_update_from_json(GoogVideoInputs_State* self,
                                                  const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogVideoInputs_State_json_decode_callback(&json_context, 0, self);
}

void GoogVideoInputs_State_set_current_input_(GoogVideoInputs_State* self,
                                              const uint32_t value) {
  bool did_change =
      (!self->data_.has_current_input || self->data_.current_input != value);
  if (did_change) {
    self->data_.has_current_input = 1;
    self->data_.current_input = value;
    GoogVideoInputs_State_on_change_(self);
  }
}

void GoogVideoInputs_State_del_current_input_(GoogVideoInputs_State* self) {
  if (!self->data_.has_current_input) {
    return;
  }

  self->data_.has_current_input = 0;
  self->data_.current_input = (uint32_t)0;
  GoogVideoInputs_State_on_change_(self);
}

void GoogVideoInputs_State_set_input_list_(GoogVideoInputs_State* self) {
  if (!self->data_.has_input_list) {
    self->data_.has_input_list = 1;
    GoogVideoInputs_State_on_change_(self);
  }
}

void GoogVideoInputs_State_del_input_list_(GoogVideoInputs_State* self) {
  if (!self->data_.has_input_list) {
    return;
  }

  self->data_.has_input_list = 0;
  for (uint32_t i = 0; i < self->data_.input_list->count; i++) {
    self->data_.store_input_list.items[i]->data_ =
        (GoogVideoInputs_InputState_Data){};
  }
  GoogVideoInputs_State_on_change_(self);
}

void GoogVideoInputs_State_on_input_list_change_(
    GoogVideoInputs_InputState_Array* nested_array,
    void* data) {
  GoogVideoInputs_State* outer_map = data;
  outer_map->data_.has_input_list = (nested_array->count > 0);
  GoogVideoInputs_State_on_change_(outer_map);
}

GoogVideoInputs_State* GoogVideoInputs_State_create(
    GoogVideoInputs_State_OnChange on_change,
    void* on_change_data) {
  GoogVideoInputs_State* self = IOTA_ALLOC(sizeof(GoogVideoInputs_State));
  GoogVideoInputs_State_init(self, on_change, on_change_data);
  return self;
}

void GoogVideoInputs_State_destroy(GoogVideoInputs_State* self) {
  GoogVideoInputs_State_deinit(self);
  IOTA_FREE(self);
}

void GoogVideoInputs_State_init(GoogVideoInputs_State* self,
                                GoogVideoInputs_State_OnChange on_change,
                                void* on_change_data) {
  *self = (GoogVideoInputs_State){
      .data_ = (GoogVideoInputs_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_current_input_ = GoogVideoInputs_State_set_current_input_,
      .del_current_input_ = GoogVideoInputs_State_del_current_input_,
      .set_input_list_ = GoogVideoInputs_State_set_input_list_,
      .del_input_list_ = GoogVideoInputs_State_del_input_list_,
  };

  self->data_.input_list = &self->data_.store_input_list;
  GoogVideoInputs_InputState_Array_init(
      self->data_.input_list, GoogVideoInputs_State_on_input_list_change_,
      self);
}

void GoogVideoInputs_State_deinit(GoogVideoInputs_State* self) {
  GoogVideoInputs_InputState_Array_resize(self->data_.input_list, 0);
}
