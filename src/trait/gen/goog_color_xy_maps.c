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
// SOURCE: gwv/goog/traits/color_xy.proto

#include "include/iota/trait/gen/goog_color_xy_maps.h"

void GoogColorXy_ColorCoordinate_Map_on_change_(
    GoogColorXy_ColorCoordinate_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorXy_ColorCoordinate_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXy_ColorCoordinate_Map* self =
      (const GoogColorXy_ColorCoordinate_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_color_y) {
    pair =
        iota_json_object_pair("colorY", iota_json_float(self->data_.color_y));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_color_x) {
    pair =
        iota_json_object_pair("colorX", iota_json_float(self->data_.color_x));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogColorXy_ColorCoordinate_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogColorXy_ColorCoordinate_Map* self =
      (GoogColorXy_ColorCoordinate_Map*)data;

  IotaField config_params_table[] = {
      iota_field_float("colorY", &self->data_.color_y, kIotaFieldRequired, 0.0,
                       1.0),

      iota_field_float("colorX", &self->data_.color_x, kIotaFieldRequired, 0.0,
                       1.0),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_color_y = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_color_x = true;
  }

  return status;
}

IotaStatus GoogColorXy_ColorCoordinate_Map_to_json(
    GoogColorXy_ColorCoordinate_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogColorXy_ColorCoordinate_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogColorXy_ColorCoordinate_Map_update_from_json(
    GoogColorXy_ColorCoordinate_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogColorXy_ColorCoordinate_Map_json_decode_callback(&json_context, 0,
                                                              self);
}

void GoogColorXy_ColorCoordinate_Map_set_color_y_(
    GoogColorXy_ColorCoordinate_Map* self,
    const float value) {
  bool did_change = (!self->data_.has_color_y || self->data_.color_y != value);
  if (did_change) {
    self->data_.has_color_y = 1;
    self->data_.color_y = value;
    GoogColorXy_ColorCoordinate_Map_on_change_(self);
  }
}

void GoogColorXy_ColorCoordinate_Map_del_color_y_(
    GoogColorXy_ColorCoordinate_Map* self) {
  if (!self->data_.has_color_y) {
    return;
  }

  self->data_.has_color_y = 0;
  self->data_.color_y = (float)0;
  GoogColorXy_ColorCoordinate_Map_on_change_(self);
}

void GoogColorXy_ColorCoordinate_Map_set_color_x_(
    GoogColorXy_ColorCoordinate_Map* self,
    const float value) {
  bool did_change = (!self->data_.has_color_x || self->data_.color_x != value);
  if (did_change) {
    self->data_.has_color_x = 1;
    self->data_.color_x = value;
    GoogColorXy_ColorCoordinate_Map_on_change_(self);
  }
}

void GoogColorXy_ColorCoordinate_Map_del_color_x_(
    GoogColorXy_ColorCoordinate_Map* self) {
  if (!self->data_.has_color_x) {
    return;
  }

  self->data_.has_color_x = 0;
  self->data_.color_x = (float)0;
  GoogColorXy_ColorCoordinate_Map_on_change_(self);
}

void GoogColorXy_ColorCoordinate_Map_init(
    GoogColorXy_ColorCoordinate_Map* self,
    GoogColorXy_ColorCoordinate_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogColorXy_ColorCoordinate_Map){
      .data_ = (GoogColorXy_ColorCoordinate_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_color_y_ = GoogColorXy_ColorCoordinate_Map_set_color_y_,
      .del_color_y_ = GoogColorXy_ColorCoordinate_Map_del_color_y_,
      .set_color_x_ = GoogColorXy_ColorCoordinate_Map_set_color_x_,
      .del_color_x_ = GoogColorXy_ColorCoordinate_Map_del_color_x_,
  };
}

void GoogColorXy_SetConfig_Params_Map_on_change_(
    GoogColorXy_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorXy_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXy_SetConfig_Params_Map* self =
      (const GoogColorXy_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_color_setting) {
    pair = iota_json_object_pair(
        "colorSetting",
        iota_json_object_callback(
            GoogColorXy_ColorCoordinate_Map_json_encode_callback,
            self->data_.color_setting));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogColorXy_SetConfig_Params_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogColorXy_SetConfig_Params_Map* self =
      (GoogColorXy_SetConfig_Params_Map*)data;

  IotaField config_params_table[] = {
      iota_field_decode_callback(
          "colorSetting", GoogColorXy_ColorCoordinate_Map_json_decode_callback,
          self->data_.color_setting, kIotaFieldOptional),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_color_setting = true;
  }

  return status;
}

IotaStatus GoogColorXy_SetConfig_Params_Map_to_json(
    GoogColorXy_SetConfig_Params_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogColorXy_SetConfig_Params_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogColorXy_SetConfig_Params_Map_update_from_json(
    GoogColorXy_SetConfig_Params_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogColorXy_SetConfig_Params_Map_json_decode_callback(&json_context, 0,
                                                               self);
}

void GoogColorXy_SetConfig_Params_Map_set_color_setting_(
    GoogColorXy_SetConfig_Params_Map* self) {
  if (!self->data_.has_color_setting) {
    self->data_.has_color_setting = 1;
    GoogColorXy_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogColorXy_SetConfig_Params_Map_del_color_setting_(
    GoogColorXy_SetConfig_Params_Map* self) {
  if (!self->data_.has_color_setting) {
    return;
  }

  self->data_.has_color_setting = 0;
  self->data_.store_color_setting.data_ = (GoogColorXy_ColorCoordinate_Data){};
  GoogColorXy_SetConfig_Params_Map_on_change_(self);
}

void GoogColorXy_SetConfig_Params_Map_on_color_setting_change_(
    GoogColorXy_ColorCoordinate_Map* nested_map,
    void* data) {
  GoogColorXy_SetConfig_Params_Map* outer_map = data;
  outer_map->data_.has_color_setting = 1;
  GoogColorXy_SetConfig_Params_Map_on_change_(outer_map);
}

void GoogColorXy_SetConfig_Params_Map_init(
    GoogColorXy_SetConfig_Params_Map* self,
    GoogColorXy_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogColorXy_SetConfig_Params_Map){
      .data_ = (GoogColorXy_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_color_setting_ = GoogColorXy_SetConfig_Params_Map_set_color_setting_,
      .del_color_setting_ = GoogColorXy_SetConfig_Params_Map_del_color_setting_,
  };

  self->data_.color_setting = &self->data_.store_color_setting;
  GoogColorXy_ColorCoordinate_Map_init(
      self->data_.color_setting,
      GoogColorXy_SetConfig_Params_Map_on_color_setting_change_, self);
}

void GoogColorXy_SetConfig_Results_Map_on_change_(
    GoogColorXy_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorXy_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

IotaStatus GoogColorXy_SetConfig_Results_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  // No fields.
  return kIotaStatusSuccess;
}

IotaStatus GoogColorXy_SetConfig_Results_Map_to_json(
    GoogColorXy_SetConfig_Results_Map* self,
    IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogColorXy_SetConfig_Results_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogColorXy_SetConfig_Results_Map_update_from_json(
    GoogColorXy_SetConfig_Results_Map* self,
    const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogColorXy_SetConfig_Results_Map_json_decode_callback(&json_context,
                                                                0, self);
}

void GoogColorXy_SetConfig_Results_Map_init(
    GoogColorXy_SetConfig_Results_Map* self,
    GoogColorXy_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogColorXy_SetConfig_Results_Map){
      .data_ = (GoogColorXy_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogColorXy_State_Map_on_change_(GoogColorXy_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorXy_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorXy_State_Map* self = (const GoogColorXy_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_color_cap_red) {
    pair = iota_json_object_pair(
        "colorCapRed", iota_json_object_callback(
                           GoogColorXy_ColorCoordinate_Map_json_encode_callback,
                           self->data_.color_cap_red));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_color_cap_green) {
    pair = iota_json_object_pair(
        "colorCapGreen",
        iota_json_object_callback(
            GoogColorXy_ColorCoordinate_Map_json_encode_callback,
            self->data_.color_cap_green));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_color_cap_blue) {
    pair = iota_json_object_pair(
        "colorCapBlue",
        iota_json_object_callback(
            GoogColorXy_ColorCoordinate_Map_json_encode_callback,
            self->data_.color_cap_blue));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_color_setting) {
    pair = iota_json_object_pair(
        "colorSetting",
        iota_json_object_callback(
            GoogColorXy_ColorCoordinate_Map_json_encode_callback,
            self->data_.color_setting));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

IotaStatus GoogColorXy_State_Map_json_decode_callback(
    const IotaJsonContext* json_context,
    size_t parent_token,
    void* data) {
  GoogColorXy_State_Map* self = (GoogColorXy_State_Map*)data;

  IotaField config_params_table[] = {
      iota_field_decode_callback(
          "colorCapRed", GoogColorXy_ColorCoordinate_Map_json_decode_callback,
          self->data_.color_cap_red, kIotaFieldRequired),

      iota_field_decode_callback(
          "colorCapGreen", GoogColorXy_ColorCoordinate_Map_json_decode_callback,
          self->data_.color_cap_green, kIotaFieldRequired),

      iota_field_decode_callback(
          "colorCapBlue", GoogColorXy_ColorCoordinate_Map_json_decode_callback,
          self->data_.color_cap_blue, kIotaFieldRequired),

      iota_field_decode_callback(
          "colorSetting", GoogColorXy_ColorCoordinate_Map_json_decode_callback,
          self->data_.color_setting, kIotaFieldRequired),
  };

  IotaStatus status = iota_scan_json(
      json_context, config_params_table,
      iota_field_count(sizeof(config_params_table)), parent_token);
  if (!is_iota_status_success(status)) {
    return status;
  }

  if (config_params_table[0].is_present) {
    self->data_.has_color_cap_red = true;
  }
  if (config_params_table[1].is_present) {
    self->data_.has_color_cap_green = true;
  }
  if (config_params_table[2].is_present) {
    self->data_.has_color_cap_blue = true;
  }
  if (config_params_table[3].is_present) {
    self->data_.has_color_setting = true;
  }

  return status;
}

IotaStatus GoogColorXy_State_Map_to_json(GoogColorXy_State_Map* self,
                                         IotaBuffer* result) {
  IotaJsonValue json_value = iota_json_object_callback(
      GoogColorXy_State_Map_json_encode_callback, self);
  if (!iota_json_encode_value(&json_value, result)) {
    return kIotaStatusUnknown;
  }

  return kIotaStatusSuccess;
}

IotaStatus GoogColorXy_State_Map_update_from_json(GoogColorXy_State_Map* self,
                                                  const IotaConstBuffer* json) {
  IotaJsonContext json_context;
  IotaStatus status = iota_tokenize_json(&json_context, json);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogColorXy_State_Map_json_decode_callback(&json_context, 0, self);
}

void GoogColorXy_State_Map_set_color_cap_red_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_cap_red) {
    self->data_.has_color_cap_red = 1;
    GoogColorXy_State_Map_on_change_(self);
  }
}

void GoogColorXy_State_Map_del_color_cap_red_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_cap_red) {
    return;
  }

  self->data_.has_color_cap_red = 0;
  self->data_.store_color_cap_red.data_ = (GoogColorXy_ColorCoordinate_Data){};
  GoogColorXy_State_Map_on_change_(self);
}

void GoogColorXy_State_Map_on_color_cap_red_change_(
    GoogColorXy_ColorCoordinate_Map* nested_map,
    void* data) {
  GoogColorXy_State_Map* outer_map = data;
  outer_map->data_.has_color_cap_red = 1;
  GoogColorXy_State_Map_on_change_(outer_map);
}

void GoogColorXy_State_Map_set_color_cap_green_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_cap_green) {
    self->data_.has_color_cap_green = 1;
    GoogColorXy_State_Map_on_change_(self);
  }
}

void GoogColorXy_State_Map_del_color_cap_green_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_cap_green) {
    return;
  }

  self->data_.has_color_cap_green = 0;
  self->data_.store_color_cap_green.data_ =
      (GoogColorXy_ColorCoordinate_Data){};
  GoogColorXy_State_Map_on_change_(self);
}

void GoogColorXy_State_Map_on_color_cap_green_change_(
    GoogColorXy_ColorCoordinate_Map* nested_map,
    void* data) {
  GoogColorXy_State_Map* outer_map = data;
  outer_map->data_.has_color_cap_green = 1;
  GoogColorXy_State_Map_on_change_(outer_map);
}

void GoogColorXy_State_Map_set_color_cap_blue_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_cap_blue) {
    self->data_.has_color_cap_blue = 1;
    GoogColorXy_State_Map_on_change_(self);
  }
}

void GoogColorXy_State_Map_del_color_cap_blue_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_cap_blue) {
    return;
  }

  self->data_.has_color_cap_blue = 0;
  self->data_.store_color_cap_blue.data_ = (GoogColorXy_ColorCoordinate_Data){};
  GoogColorXy_State_Map_on_change_(self);
}

void GoogColorXy_State_Map_on_color_cap_blue_change_(
    GoogColorXy_ColorCoordinate_Map* nested_map,
    void* data) {
  GoogColorXy_State_Map* outer_map = data;
  outer_map->data_.has_color_cap_blue = 1;
  GoogColorXy_State_Map_on_change_(outer_map);
}

void GoogColorXy_State_Map_set_color_setting_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_setting) {
    self->data_.has_color_setting = 1;
    GoogColorXy_State_Map_on_change_(self);
  }
}

void GoogColorXy_State_Map_del_color_setting_(GoogColorXy_State_Map* self) {
  if (!self->data_.has_color_setting) {
    return;
  }

  self->data_.has_color_setting = 0;
  self->data_.store_color_setting.data_ = (GoogColorXy_ColorCoordinate_Data){};
  GoogColorXy_State_Map_on_change_(self);
}

void GoogColorXy_State_Map_on_color_setting_change_(
    GoogColorXy_ColorCoordinate_Map* nested_map,
    void* data) {
  GoogColorXy_State_Map* outer_map = data;
  outer_map->data_.has_color_setting = 1;
  GoogColorXy_State_Map_on_change_(outer_map);
}

void GoogColorXy_State_Map_init(GoogColorXy_State_Map* self,
                                GoogColorXy_State_Map_OnChange on_change,
                                void* on_change_data) {
  *self = (GoogColorXy_State_Map){
      .data_ = (GoogColorXy_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_color_cap_red_ = GoogColorXy_State_Map_set_color_cap_red_,
      .del_color_cap_red_ = GoogColorXy_State_Map_del_color_cap_red_,
      .set_color_cap_green_ = GoogColorXy_State_Map_set_color_cap_green_,
      .del_color_cap_green_ = GoogColorXy_State_Map_del_color_cap_green_,
      .set_color_cap_blue_ = GoogColorXy_State_Map_set_color_cap_blue_,
      .del_color_cap_blue_ = GoogColorXy_State_Map_del_color_cap_blue_,
      .set_color_setting_ = GoogColorXy_State_Map_set_color_setting_,
      .del_color_setting_ = GoogColorXy_State_Map_del_color_setting_,
  };

  self->data_.color_cap_red = &self->data_.store_color_cap_red;
  GoogColorXy_ColorCoordinate_Map_init(
      self->data_.color_cap_red, GoogColorXy_State_Map_on_color_cap_red_change_,
      self);
  self->data_.color_cap_green = &self->data_.store_color_cap_green;
  GoogColorXy_ColorCoordinate_Map_init(
      self->data_.color_cap_green,
      GoogColorXy_State_Map_on_color_cap_green_change_, self);
  self->data_.color_cap_blue = &self->data_.store_color_cap_blue;
  GoogColorXy_ColorCoordinate_Map_init(
      self->data_.color_cap_blue,
      GoogColorXy_State_Map_on_color_cap_blue_change_, self);
  self->data_.color_setting = &self->data_.store_color_setting;
  GoogColorXy_ColorCoordinate_Map_init(
      self->data_.color_setting, GoogColorXy_State_Map_on_color_setting_change_,
      self);
}
