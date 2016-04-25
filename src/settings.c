// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/settings.h"

#include <string.h>

#include "src/jsmn_utils.h"
#include "src/json_encoder.h"
#include "src/log.h"

static const char kRefreshTokenName[] = "oauth2_refresh_token";
static const char kAccessTokenName[] = "oauth2_access_token";
static const char kExpirationName[] = "oauth2_expiration_time";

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

  ++settings->version;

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

  ++settings->version;

  return kIotaStatusSuccess;
}

IotaStatus iota_settings_parse(const IotaConstBuffer* json_settings,
                               IotaSettings* settings) {
  // TODO(jmccullough): Move parsing to common json code.
  static const int kMaxTokens = 256;
  jsmntok_t tokens[kMaxTokens];
  jsmn_parser parser;

  jsmn_init(&parser);

  const uint8_t* json;
  size_t json_len;

  iota_const_buffer_get_bytes(json_settings, &json, &json_len);

  int count =
      jsmn_parse(&parser, (const char*)json, json_len, tokens, kMaxTokens);
  if (count <= 0) {
    IOTA_LOG_ERROR("Failed to parse json\n");
    return false;
  }

  if (tokens[0].type != JSMN_OBJECT) {
    IOTA_LOG_ERROR("Expecting top-level object\n");
  }

  int refresh_token_index = -1;
  int access_token_index = -1;
  int expiration_token_index = -1;
  for (int i = 0; i < count; ++i) {
    // Only compare top-level tokens.
    if ((tokens[i].parent == 0) &&
        (iota_json_strcmp(json_settings, &tokens[i], kRefreshTokenName))) {
      refresh_token_index = i;
    }
    if ((tokens[i].parent == 0) &&
        (iota_json_strcmp(json_settings, &tokens[i], kAccessTokenName))) {
      access_token_index = i;
    }
    if ((tokens[i].parent == 0) &&
        (iota_json_strcmp(json_settings, &tokens[i], kExpirationName))) {
      expiration_token_index = i;
    }

    if ((refresh_token_index > 0) &&
        (tokens[i].parent == refresh_token_index) &&
        (tokens[i].type == JSMN_STRING)) {
      size_t len = tokens[i].end - tokens[i].start;
      if (len > sizeof(settings->oauth2_refresh_token)) {
        return kIotaStatusJsonParserValueTooLong;
      }
      strncpy(settings->oauth2_refresh_token,
              (const char*)json + tokens[i].start, len);
    }
    if ((access_token_index > 0) && (tokens[i].parent == access_token_index) &&
        (tokens[i].type == JSMN_STRING)) {
      size_t len = tokens[i].end - tokens[i].start;
      if (len > sizeof(settings->oauth2_access_token)) {
        return kIotaStatusJsonParserValueTooLong;
      }
      strncpy(settings->oauth2_access_token,
              (const char*)json + tokens[i].start, len);
    }
    if ((expiration_token_index > 0) &&
        (tokens[i].parent == expiration_token_index) &&
        (tokens[i].type == JSMN_PRIMITIVE)) {
      settings->oauth2_expiration_time =
          strtoll((const char*)json + tokens[i].start, NULL, 10);
    }
  }
  return kIotaStatusSuccess;
}

IotaStatus iota_settings_serialize(const IotaSettings* settings,
                                   uint32_t* serialized_version,
                                   IotaBuffer* buffer) {
  if (serialized_version != NULL) {
    *serialized_version = settings->version;
  }

  IotaJsonObjectPair values[3] = {};
  size_t value_count = 0;

  if (strlen(settings->oauth2_refresh_token)) {
    values[value_count++] = iota_json_object_pair(
        kRefreshTokenName, iota_json_string(settings->oauth2_refresh_token));
  }
  if (strlen(settings->oauth2_access_token)) {
    values[value_count++] = iota_json_object_pair(
        kAccessTokenName, iota_json_string(settings->oauth2_access_token));
    values[value_count++] = iota_json_object_pair(
        kExpirationName, iota_json_int64(settings->oauth2_expiration_time));
  }

  IotaJsonObject obj = iota_json_object(values, value_count);

  return iota_json_encode_object(&obj, buffer)
             ? kIotaStatusSuccess
             : kIotaStatusJsonSerializationFailed;
}

IotaStatus iota_settings_save(IotaSettings* settings,
                              IotaBuffer* scratch_buffer,
                              IotaStorageProvider* storage) {
  uint32_t version;

  IotaStatus status =
      iota_settings_serialize(settings, &version, scratch_buffer);
  if (!iota_status_is_success(status)) {
    IOTA_LOG_ERROR("Failed to serialize settings: %d\n", status);
    return status;
  }

  uint8_t* bytes;
  size_t bytes_len;
  size_t bytes_capacity;
  iota_buffer_get_bytes(scratch_buffer, &bytes, &bytes_len, &bytes_capacity);

  IotaStatus put_status =
      storage->put(storage, kIotaStorageFileNameSettings, bytes, bytes_len);
  if (!iota_status_is_success(put_status)) {
    IOTA_LOG_ERROR("Failed to write settings: %d\n", put_status);
    return put_status;
  }

  iota_settings_mark_persisted(settings, version);

  iota_buffer_reset(scratch_buffer);

  return kIotaStatusSuccess;
}

IotaStatus iota_settings_load(IotaSettings* settings,
                              IotaBuffer* scratch_buffer,
                              IotaStorageProvider* storage) {
  uint8_t* bytes;
  size_t bytes_len;
  size_t bytes_capacity;
  iota_buffer_get_bytes(scratch_buffer, &bytes, &bytes_len, &bytes_capacity);

  IotaStatus get_status = storage->get(storage, kIotaStorageFileNameSettings,
                                       bytes, bytes_capacity, &bytes_len);

  if (!iota_status_is_success(get_status)) {
    return get_status;
  }

  IotaConstBuffer settings_buf = iota_const_buffer(bytes, bytes_len);

  IotaStatus parse_status = iota_settings_parse(&settings_buf, settings);

  iota_buffer_reset(scratch_buffer);

  return parse_status;
}
