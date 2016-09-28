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
// SOURCE: gwv/goog/traits/hvac_subsystem_controller.proto

#include "include/iota/trait/gen/goog_hvac_subsystem_controller_maps.h"

void GoogHvacSubsystemController_SetConfig_Params_Map_on_change_(
    GoogHvacSubsystemController_SetConfig_Params_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogHvacSubsystemController_SetConfig_Params_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogHvacSubsystemController_SetConfig_Params_Map* self =
      (const GoogHvacSubsystemController_SetConfig_Params_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_controller_mode) {
    pair = iota_json_object_pair(
        "controllerMode",
        iota_json_string(
            GoogHvacSubsystemController_ControllerMode_value_to_str(
                self->data_.controller_mode)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogHvacSubsystemController_SetConfig_Params_Map_set_controller_mode_(
    GoogHvacSubsystemController_SetConfig_Params_Map* self,
    const GoogHvacSubsystemController_ControllerMode value) {
  bool did_change = (!self->data_.has_controller_mode ||
                     self->data_.controller_mode != value);
  if (did_change) {
    self->data_.has_controller_mode = 1;
    self->data_.controller_mode = value;
    GoogHvacSubsystemController_SetConfig_Params_Map_on_change_(self);
  }
}

void GoogHvacSubsystemController_SetConfig_Params_Map_del_controller_mode_(
    GoogHvacSubsystemController_SetConfig_Params_Map* self) {
  if (!self->data_.has_controller_mode) {
    return;
  }

  self->data_.has_controller_mode = 0;
  self->data_.controller_mode = (GoogHvacSubsystemController_ControllerMode)0;
  GoogHvacSubsystemController_SetConfig_Params_Map_on_change_(self);
}

void GoogHvacSubsystemController_SetConfig_Params_Map_init(
    GoogHvacSubsystemController_SetConfig_Params_Map* self,
    GoogHvacSubsystemController_SetConfig_Params_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogHvacSubsystemController_SetConfig_Params_Map){
      .data_ = (GoogHvacSubsystemController_SetConfig_Params_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_controller_mode_ =
          GoogHvacSubsystemController_SetConfig_Params_Map_set_controller_mode_,
      .del_controller_mode_ =
          GoogHvacSubsystemController_SetConfig_Params_Map_del_controller_mode_,
  };
}

void GoogHvacSubsystemController_SetConfig_Results_Map_on_change_(
    GoogHvacSubsystemController_SetConfig_Results_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogHvacSubsystemController_SetConfig_Results_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // No fields.
  return true;
}

void GoogHvacSubsystemController_SetConfig_Results_Map_init(
    GoogHvacSubsystemController_SetConfig_Results_Map* self,
    GoogHvacSubsystemController_SetConfig_Results_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogHvacSubsystemController_SetConfig_Results_Map){
      .data_ = (GoogHvacSubsystemController_SetConfig_Results_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
  };
}

void GoogHvacSubsystemController_State_Map_on_change_(
    GoogHvacSubsystemController_State_Map* self) {
  if (self->on_change_) {
    self->on_change_(self, self->on_change_data_);
  }
}

bool GoogHvacSubsystemController_State_Map_json_encode_callback(
    IotaJsonObjectCallbackContext* context,
    const void* data) {
  // The struct we're trying to encode.
  const GoogHvacSubsystemController_State_Map* self =
      (const GoogHvacSubsystemController_State_Map*)data;
  IotaJsonObjectPair pair = {};

  if (self->data_.has_controller_mode) {
    pair = iota_json_object_pair(
        "controllerMode",
        iota_json_string(
            GoogHvacSubsystemController_ControllerMode_value_to_str(
                self->data_.controller_mode)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_subsystem_state) {
    pair = iota_json_object_pair(
        "subsystemState",
        iota_json_string(
            GoogHvacSubsystemController_SubsystemState_value_to_str(
                self->data_.subsystem_state)));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_supports_mode_disabled) {
    pair = iota_json_object_pair(
        "supportsModeDisabled",
        iota_json_boolean(self->data_.supports_mode_disabled));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_supports_mode_always_on) {
    pair = iota_json_object_pair(
        "supportsModeAlwaysOn",
        iota_json_boolean(self->data_.supports_mode_always_on));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  if (self->data_.has_supports_mode_auto) {
    pair = iota_json_object_pair(
        "supportsModeAuto", iota_json_boolean(self->data_.supports_mode_auto));
    if (!iota_json_object_callback_append(context, &pair)) {
      return false;
    }
  }
  return true;
}

void GoogHvacSubsystemController_State_Map_set_controller_mode_(
    GoogHvacSubsystemController_State_Map* self,
    const GoogHvacSubsystemController_ControllerMode value) {
  bool did_change = (!self->data_.has_controller_mode ||
                     self->data_.controller_mode != value);
  if (did_change) {
    self->data_.has_controller_mode = 1;
    self->data_.controller_mode = value;
    GoogHvacSubsystemController_State_Map_on_change_(self);
  }
}

void GoogHvacSubsystemController_State_Map_del_controller_mode_(
    GoogHvacSubsystemController_State_Map* self) {
  if (!self->data_.has_controller_mode) {
    return;
  }

  self->data_.has_controller_mode = 0;
  self->data_.controller_mode = (GoogHvacSubsystemController_ControllerMode)0;
  GoogHvacSubsystemController_State_Map_on_change_(self);
}

void GoogHvacSubsystemController_State_Map_set_subsystem_state_(
    GoogHvacSubsystemController_State_Map* self,
    const GoogHvacSubsystemController_SubsystemState value) {
  bool did_change = (!self->data_.has_subsystem_state ||
                     self->data_.subsystem_state != value);
  if (did_change) {
    self->data_.has_subsystem_state = 1;
    self->data_.subsystem_state = value;
    GoogHvacSubsystemController_State_Map_on_change_(self);
  }
}

void GoogHvacSubsystemController_State_Map_del_subsystem_state_(
    GoogHvacSubsystemController_State_Map* self) {
  if (!self->data_.has_subsystem_state) {
    return;
  }

  self->data_.has_subsystem_state = 0;
  self->data_.subsystem_state = (GoogHvacSubsystemController_SubsystemState)0;
  GoogHvacSubsystemController_State_Map_on_change_(self);
}

void GoogHvacSubsystemController_State_Map_set_supports_mode_disabled_(
    GoogHvacSubsystemController_State_Map* self,
    const bool value) {
  bool did_change = (!self->data_.has_supports_mode_disabled ||
                     self->data_.supports_mode_disabled != value);
  if (did_change) {
    self->data_.has_supports_mode_disabled = 1;
    self->data_.supports_mode_disabled = value;
    GoogHvacSubsystemController_State_Map_on_change_(self);
  }
}

void GoogHvacSubsystemController_State_Map_del_supports_mode_disabled_(
    GoogHvacSubsystemController_State_Map* self) {
  if (!self->data_.has_supports_mode_disabled) {
    return;
  }

  self->data_.has_supports_mode_disabled = 0;
  self->data_.supports_mode_disabled = (bool)0;
  GoogHvacSubsystemController_State_Map_on_change_(self);
}

void GoogHvacSubsystemController_State_Map_set_supports_mode_always_on_(
    GoogHvacSubsystemController_State_Map* self,
    const bool value) {
  bool did_change = (!self->data_.has_supports_mode_always_on ||
                     self->data_.supports_mode_always_on != value);
  if (did_change) {
    self->data_.has_supports_mode_always_on = 1;
    self->data_.supports_mode_always_on = value;
    GoogHvacSubsystemController_State_Map_on_change_(self);
  }
}

void GoogHvacSubsystemController_State_Map_del_supports_mode_always_on_(
    GoogHvacSubsystemController_State_Map* self) {
  if (!self->data_.has_supports_mode_always_on) {
    return;
  }

  self->data_.has_supports_mode_always_on = 0;
  self->data_.supports_mode_always_on = (bool)0;
  GoogHvacSubsystemController_State_Map_on_change_(self);
}

void GoogHvacSubsystemController_State_Map_set_supports_mode_auto_(
    GoogHvacSubsystemController_State_Map* self,
    const bool value) {
  bool did_change = (!self->data_.has_supports_mode_auto ||
                     self->data_.supports_mode_auto != value);
  if (did_change) {
    self->data_.has_supports_mode_auto = 1;
    self->data_.supports_mode_auto = value;
    GoogHvacSubsystemController_State_Map_on_change_(self);
  }
}

void GoogHvacSubsystemController_State_Map_del_supports_mode_auto_(
    GoogHvacSubsystemController_State_Map* self) {
  if (!self->data_.has_supports_mode_auto) {
    return;
  }

  self->data_.has_supports_mode_auto = 0;
  self->data_.supports_mode_auto = (bool)0;
  GoogHvacSubsystemController_State_Map_on_change_(self);
}

void GoogHvacSubsystemController_State_Map_init(
    GoogHvacSubsystemController_State_Map* self,
    GoogHvacSubsystemController_State_Map_OnChange on_change,
    void* on_change_data) {
  *self = (GoogHvacSubsystemController_State_Map){
      .data_ = (GoogHvacSubsystemController_State_Data){},
      .on_change_ = on_change,
      .on_change_data_ = on_change_data,
      .set_controller_mode_ =
          GoogHvacSubsystemController_State_Map_set_controller_mode_,
      .del_controller_mode_ =
          GoogHvacSubsystemController_State_Map_del_controller_mode_,
      .set_subsystem_state_ =
          GoogHvacSubsystemController_State_Map_set_subsystem_state_,
      .del_subsystem_state_ =
          GoogHvacSubsystemController_State_Map_del_subsystem_state_,
      .set_supports_mode_disabled_ =
          GoogHvacSubsystemController_State_Map_set_supports_mode_disabled_,
      .del_supports_mode_disabled_ =
          GoogHvacSubsystemController_State_Map_del_supports_mode_disabled_,
      .set_supports_mode_always_on_ =
          GoogHvacSubsystemController_State_Map_set_supports_mode_always_on_,
      .del_supports_mode_always_on_ =
          GoogHvacSubsystemController_State_Map_del_supports_mode_always_on_,
      .set_supports_mode_auto_ =
          GoogHvacSubsystemController_State_Map_set_supports_mode_auto_,
      .del_supports_mode_auto_ =
          GoogHvacSubsystemController_State_Map_del_supports_mode_auto_,
  };
}
