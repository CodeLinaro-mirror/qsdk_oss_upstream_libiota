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

#include "iota/daemon.h"

#include "iota/alloc.h"
#include "iota/json_parser.h"
#include "src/json_encoder.h"
#include "src/log.h"

IotaDevice* iota_daemon_get_device(IotaDaemon* daemon) {
  return daemon->device;
}

IotaSettings* iota_daemon_get_settings(IotaDaemon* daemon) {
  return &daemon->settings;
}

IotaWeaveCloud* iota_daemon_get_weave_cloud(IotaDaemon* daemon) {
  return &daemon->cloud;
}

void iota_daemon_destroy(IotaDaemon* daemon) {
  if (daemon == NULL) {
    return;
  }

  iota_weave_cloud_destroy(&daemon->cloud);
  iota_device_destroy(daemon->device);

  IOTA_FREE(daemon);
}

GoogDevice* iota_daemon_get_goog_device(IotaDaemon* daemon) {
  return (GoogDevice*)iota_device_get_trait(daemon->device, 0);
}

// Pre-declaration for the device function data.
IotaStatus GoogDevice_State_jsmn_decode_(const IotaJsonContext* json_context,
                                         size_t parent_token,
                                         GoogDevice_State* obj);
bool GoogDevice_State_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data);

IotaStatus iota_daemon_read_device_state(IotaDaemon* daemon,
                                         GoogDevice_State* state) {
  if (daemon->providers.storage == NULL) {
    return kIotaStatusStorageError;
  }
  iota_buffer_reset(&daemon->cloud.scratch_buf);
  uint8_t* bytes;
  size_t length;
  size_t capacity;
  iota_buffer_get_bytes(&daemon->cloud.scratch_buf, &bytes, &length, &capacity);

  size_t result_len = 0;
  IotaStatus status = daemon->providers.storage->get(
      daemon->providers.storage, kIotaStorageFileNameGoogDeviceState, bytes,
      capacity, &result_len);

  if (!is_iota_status_success(status)) {
    return status;
  }

  IotaConstBuffer json_buffer = iota_const_buffer(bytes, result_len);
  IotaJsonContext json_context = {};
  status = iota_tokenize_json(&json_context, &json_buffer);
  if (!is_iota_status_success(status)) {
    return status;
  }

  return GoogDevice_State_jsmn_decode_(&json_context, 0, state);
}

IotaStatus iota_daemon_write_device_state(IotaDaemon* daemon,
                                          const GoogDevice_State* state) {
  if (daemon->providers.storage == NULL) {
    return kIotaStatusStorageError;
  }
  iota_buffer_reset(&daemon->cloud.scratch_buf);
  IotaJsonValue state_obj = iota_json_object_callback(
      GoogDevice_State_json_encode_callback_, (void*)state);

  if (!iota_json_encode_value(&state_obj, &daemon->cloud.scratch_buf)) {
    return kIotaStatusJsonSerializationFailed;
  }

  uint8_t* bytes;
  size_t length;
  size_t capacity;
  iota_buffer_get_bytes(&daemon->cloud.scratch_buf, &bytes, &length, &capacity);

  IOTA_LOG_DEBUG("Device State: %.*s", (int)length, bytes);

  return daemon->providers.storage->put(daemon->providers.storage,
                                        kIotaStorageFileNameGoogDeviceState,
                                        bytes, length);
}
