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
// SOURCE: gwv/goog/traits/color_temp.proto

#include "include/iota/trait/gen/goog_color_temp_maps.h"

void GoogColorTemp_SetConfig_Params_Map_on_change_(
    GoogColorTemp_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorTemp_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorTemp_SetConfig_Params_Map* self =
      (const GoogColorTemp_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_color_temp) {
    pair = iota_json_object_pair("colorTemp",
                                 iota_json_int32(self->data_.color_temp));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogColorTemp_SetConfig_Params_Map_set_color_temp_(
    GoogColorTemp_SetConfig_Params_Map* self,
    const int32_t value) {
  bool did_change =
      (!self->data_.has_color_temp || self->data_.color_temp != value);
  if (did_change) {
    self->data_.has_color_temp = 1;
    self->data_.color_temp = value;
    GoogColorTemp_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogColorTemp_SetConfig_Params_Map_del_color_temp_(
    GoogColorTemp_SetConfig_Params_Map* self) {
  if (!self->data_.has_color_temp) {
    return;
  }

  self->data_.has_color_temp = 0;
  self->data_.color_temp = (int32_t)0;
  GoogColorTemp_SetConfig_Params_Map_on_change_(self);
}

void GoogColorTemp_SetConfig_Params_Map_init(
    GoogColorTemp_SetConfig_Params_Map* self,
    GoogColorTemp_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogColorTemp_SetConfig_Params_Map){
      .data_ = (GoogColorTemp_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_color_temp_ = GoogColorTemp_SetConfig_Params_Map_set_color_temp_,
      .del_color_temp_ = GoogColorTemp_SetConfig_Params_Map_del_color_temp_,
  };
}

void GoogColorTemp_SetConfig_Results_Map_on_change_(
    GoogColorTemp_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorTemp_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

void GoogColorTemp_SetConfig_Results_Map_init(
    GoogColorTemp_SetConfig_Results_Map* self,
    GoogColorTemp_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogColorTemp_SetConfig_Results_Map){
      .data_ = (GoogColorTemp_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogColorTemp_State_Map_on_change_(GoogColorTemp_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogColorTemp_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogColorTemp_State_Map* self = (const GoogColorTemp_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_color_temp) {
    pair = iota_json_object_pair("colorTemp",
                                 iota_json_int32(self->data_.color_temp));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_min_color_temp) {
    pair = iota_json_object_pair("minColorTemp",
                                 iota_json_int32(self->data_.min_color_temp));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_max_color_temp) {
    pair = iota_json_object_pair("maxColorTemp",
                                 iota_json_int32(self->data_.max_color_temp));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogColorTemp_State_Map_set_color_temp_(GoogColorTemp_State_Map* self,
                                             const int32_t value) {
  bool did_change =
      (!self->data_.has_color_temp || self->data_.color_temp != value);
  if (did_change) {
    self->data_.has_color_temp = 1;
    self->data_.color_temp = value;
    GoogColorTemp_State_Map_on_change_(self);
  }
}

void GoogColorTemp_State_Map_del_color_temp_(GoogColorTemp_State_Map* self) {
  if (!self->data_.has_color_temp) {
    return;
  }

  self->data_.has_color_temp = 0;
  self->data_.color_temp = (int32_t)0;
  GoogColorTemp_State_Map_on_change_(self);
}

void GoogColorTemp_State_Map_set_min_color_temp_(GoogColorTemp_State_Map* self,
                                                 const int32_t value) {
  bool did_change =
      (!self->data_.has_min_color_temp || self->data_.min_color_temp != value);
  if (did_change) {
    self->data_.has_min_color_temp = 1;
    self->data_.min_color_temp = value;
    GoogColorTemp_State_Map_on_change_(self);
  }
}

void GoogColorTemp_State_Map_del_min_color_temp_(
    GoogColorTemp_State_Map* self) {
  if (!self->data_.has_min_color_temp) {
    return;
  }

  self->data_.has_min_color_temp = 0;
  self->data_.min_color_temp = (int32_t)0;
  GoogColorTemp_State_Map_on_change_(self);
}

void GoogColorTemp_State_Map_set_max_color_temp_(GoogColorTemp_State_Map* self,
                                                 const int32_t value) {
  bool did_change =
      (!self->data_.has_max_color_temp || self->data_.max_color_temp != value);
  if (did_change) {
    self->data_.has_max_color_temp = 1;
    self->data_.max_color_temp = value;
    GoogColorTemp_State_Map_on_change_(self);
  }
}

void GoogColorTemp_State_Map_del_max_color_temp_(
    GoogColorTemp_State_Map* self) {
  if (!self->data_.has_max_color_temp) {
    return;
  }

  self->data_.has_max_color_temp = 0;
  self->data_.max_color_temp = (int32_t)0;
  GoogColorTemp_State_Map_on_change_(self);
}

void GoogColorTemp_State_Map_init(GoogColorTemp_State_Map* self,
                                  GoogColorTemp_State_Map_OnChange on_change,
                                  void* on_change_data) {
  *self = (GoogColorTemp_State_Map){
      .data_ = (GoogColorTemp_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_color_temp_ = GoogColorTemp_State_Map_set_color_temp_,
      .del_color_temp_ = GoogColorTemp_State_Map_del_color_temp_,
      .set_min_color_temp_ = GoogColorTemp_State_Map_set_min_color_temp_,
      .del_min_color_temp_ = GoogColorTemp_State_Map_del_min_color_temp_,
      .set_max_color_temp_ = GoogColorTemp_State_Map_set_max_color_temp_,
      .del_max_color_temp_ = GoogColorTemp_State_Map_del_max_color_temp_,
  };
}
