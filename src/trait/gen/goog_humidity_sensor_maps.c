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
// SOURCE: gwv/goog/traits/humidity_sensor.proto

#include "include/iota/trait/gen/goog_humidity_sensor_maps.h"

void GoogHumiditySensor_State_Map_on_change_(
    GoogHumiditySensor_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogHumiditySensor_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogHumiditySensor_State_Map* self =
      (const GoogHumiditySensor_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_value) {
    pair = iota_json_object_pair("value", iota_json_float(self->data_.value));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogHumiditySensor_State_Map_set_value_(GoogHumiditySensor_State_Map* self,
                                             const float value) {
  bool did_change = (!self->data_.has_value || self->data_.value != value);
  if (did_change) {
    self->data_.has_value = 1;
    self->data_.value = value;
    GoogHumiditySensor_State_Map_on_change_(self);
  }
}

void GoogHumiditySensor_State_Map_del_value_(
    GoogHumiditySensor_State_Map* self) {
  if (!self->data_.has_value) {
    return;
  }

  self->data_.has_value = 0;
  self->data_.value = (float)0;
  GoogHumiditySensor_State_Map_on_change_(self);
}

void GoogHumiditySensor_State_Map_init(
    GoogHumiditySensor_State_Map* self,
    GoogHumiditySensor_State_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogHumiditySensor_State_Map){
      .data_ = (GoogHumiditySensor_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_value_ = GoogHumiditySensor_State_Map_set_value_,
      .del_value_ = GoogHumiditySensor_State_Map_del_value_,
  };
}
