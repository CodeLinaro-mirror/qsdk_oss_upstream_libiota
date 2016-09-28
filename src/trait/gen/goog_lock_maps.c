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
// SOURCE: gwv/goog/traits/lock.proto

#include "include/iota/trait/gen/goog_lock_maps.h"

void GoogLock_SetConfig_Params_Map_on_change_(
    GoogLock_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogLock_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogLock_SetConfig_Params_Map* self =
      (const GoogLock_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_locked_state) {
    pair = iota_json_object_pair(
        "lockedState", iota_json_string(GoogLock_LockedState_value_to_str(
                           self->data_.locked_state)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogLock_SetConfig_Params_Map_set_locked_state_(
    GoogLock_SetConfig_Params_Map* self,
    const GoogLock_LockedState value) {
  bool did_change =
      (!self->data_.has_locked_state || self->data_.locked_state != value);
  if (did_change) {
    self->data_.has_locked_state = 1;
    self->data_.locked_state = value;
    GoogLock_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogLock_SetConfig_Params_Map_del_locked_state_(
    GoogLock_SetConfig_Params_Map* self) {
  if (!self->data_.has_locked_state) {
    return;
  }

  self->data_.has_locked_state = 0;
  self->data_.locked_state = (GoogLock_LockedState)0;
  GoogLock_SetConfig_Params_Map_on_change_(self);
}

void GoogLock_SetConfig_Params_Map_init(
    GoogLock_SetConfig_Params_Map* self,
    GoogLock_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogLock_SetConfig_Params_Map){
      .data_ = (GoogLock_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_locked_state_ = GoogLock_SetConfig_Params_Map_set_locked_state_,
      .del_locked_state_ = GoogLock_SetConfig_Params_Map_del_locked_state_,
  };
}

void GoogLock_SetConfig_Results_Map_on_change_(
    GoogLock_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogLock_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

void GoogLock_SetConfig_Results_Map_init(
    GoogLock_SetConfig_Results_Map* self,
    GoogLock_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogLock_SetConfig_Results_Map){
      .data_ = (GoogLock_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogLock_State_Map_on_change_(GoogLock_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogLock_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogLock_State_Map* self = (const GoogLock_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_locked_state) {
    pair = iota_json_object_pair(
        "lockedState", iota_json_string(GoogLock_LockedState_value_to_str(
                           self->data_.locked_state)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_is_locking_supported) {
    pair = iota_json_object_pair(
        "isLockingSupported",
        iota_json_boolean(self->data_.is_locking_supported));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogLock_State_Map_set_locked_state_(GoogLock_State_Map* self,
                                          const GoogLock_LockedState value) {
  bool did_change =
      (!self->data_.has_locked_state || self->data_.locked_state != value);
  if (did_change) {
    self->data_.has_locked_state = 1;
    self->data_.locked_state = value;
    GoogLock_State_Map_on_change_(self);
  }
}

void GoogLock_State_Map_del_locked_state_(GoogLock_State_Map* self) {
  if (!self->data_.has_locked_state) {
    return;
  }

  self->data_.has_locked_state = 0;
  self->data_.locked_state = (GoogLock_LockedState)0;
  GoogLock_State_Map_on_change_(self);
}

void GoogLock_State_Map_set_is_locking_supported_(GoogLock_State_Map* self,
                                                  const bool value) {
  bool did_change = (!self->data_.has_is_locking_supported ||
                     self->data_.is_locking_supported != value);
  if (did_change) {
    self->data_.has_is_locking_supported = 1;
    self->data_.is_locking_supported = value;
    GoogLock_State_Map_on_change_(self);
  }
}

void GoogLock_State_Map_del_is_locking_supported_(GoogLock_State_Map* self) {
  if (!self->data_.has_is_locking_supported) {
    return;
  }

  self->data_.has_is_locking_supported = 0;
  self->data_.is_locking_supported = (bool)0;
  GoogLock_State_Map_on_change_(self);
}

void GoogLock_State_Map_init(GoogLock_State_Map* self,
                             GoogLock_State_Map_OnChange on_change,
                             void* on_change_data) {
  *self = (GoogLock_State_Map){
      .data_ = (GoogLock_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_locked_state_ = GoogLock_State_Map_set_locked_state_,
      .del_locked_state_ = GoogLock_State_Map_del_locked_state_,
      .set_is_locking_supported_ = GoogLock_State_Map_set_is_locking_supported_,
      .del_is_locking_supported_ = GoogLock_State_Map_del_is_locking_supported_,
  };
}
