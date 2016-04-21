// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/settings.h"

#include <string.h>

IotaStatus iota_settings_set_oauth2_refresh_token(
    IotaSettings* settings,
    const IotaConstBuffer* token) {
  const uint8_t* bytes;
  size_t byte_length;

  iota_const_buffer_get_bytes(token, &bytes, &byte_length);

  if (byte_length + 1 >= sizeof(settings->oauth2_refresh_token)) {
    return kIotaStatusSettingsRefreshTokenTooLong;
  }

  strncpy(settings->oauth2_refresh_token, (const char*)bytes, byte_length);

  return kIotaStatusSuccess;
}

IotaStatus iota_settings_set_oauth2_access_token(IotaSettings* settings,
                                                 const IotaConstBuffer* token,
                                                 time_t expiration_time) {
  const uint8_t* bytes;
  size_t byte_length;

  iota_const_buffer_get_bytes(token, &bytes, &byte_length);

  if (byte_length + 1 >= sizeof(settings->oauth2_access_token)) {
    return kIotaStatusSettingsAccessTokenTooLong;
  }

  strncpy(settings->oauth2_access_token, (const char*)bytes, byte_length);
  settings->oauth2_expiration_time = expiration_time;

  return kIotaStatusSuccess;
}
