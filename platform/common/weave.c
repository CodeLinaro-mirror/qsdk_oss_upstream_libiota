// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave.h"

#include "src/json_encoder.h"
#include "src/log.h"
#include "third_party/jsmn/jsmn.h"

static const char kRegistrationTicketsUrl[] =
    "/clouddevices/v1/registrationTickets/";
static const char kFinalizeFragment[] = "/finalize";
static const char kKeyParam[] = "?key=";

static const char kOauthClientId[] = "oauthClientId";
static const char kDeviceDraft[] = "deviceDraft";

static bool device_draft_trait_callback_(IotaJsonObjectCallbackContext* context,
                                         const void* data) {
  const IotaDevice* device = (const IotaDevice*)data;
  size_t trait_count = iota_device_get_trait_count(device);

  for (size_t i = 0; i < trait_count; ++i) {
    const IotaTrait* trait = iota_device_get_trait_const(device, i);
    // TODO(rginda): Trait definition?
    IotaJsonObjectPair trait_pair = iota_json_object_pair(
        iota_trait_get_name(trait),
        iota_json_object_value(iota_json_object(NULL, 0)));
    if (!iota_json_object_callback_append(context, &trait_pair)) {
      return false;
    }
  }
  return true;
}

static bool device_draft_callback_(IotaJsonObjectCallbackContext* context,
                                   const void* data) {
  static const char kTraits[] = "traits";

  // TODO(jmccullough): deviceKind, name, components, channel.
  IotaJsonObjectPair traits = iota_json_object_pair(
      kTraits, iota_json_object_callback(device_draft_trait_callback_, data));

  return iota_json_object_callback_append(context, &traits);
}

bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer) {

  if (settings->oauth2_api_key == NULL) {
    IOTA_LOG_ERROR("Missing oauth2 api key\n");
    return false;
  }
  if (settings->oauth2_client_id == NULL) {
    IOTA_LOG_ERROR("Missing oauth2 client id\n");
    return false;
  }
  if (!iota_buffer_append(url_buffer, (const uint8_t*)kRegistrationTicketsUrl,
                          strlen(kRegistrationTicketsUrl)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)registration_ticket,
                          strlen(registration_ticket)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)kKeyParam,
                          strlen(kKeyParam)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)settings->oauth2_api_key,
                          strlen(settings->oauth2_api_key))) {
    return false;
  }

  IotaJsonObjectPair values[] = {
      iota_json_object_pair(kOauthClientId,
                            iota_json_string(settings->oauth2_client_id)),
      iota_json_object_pair(kDeviceDraft,
                            iota_json_object_callback(device_draft_callback_,
                                                      (const void*)device)),
  };

  IotaJsonObject registration_object =
      iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

  return iota_json_encode_object(&registration_object, payload_buffer);
}

bool iota_weave_build_finalize_registration(const IotaSettings* settings,
                                            const IotaDevice* device,
                                            const char* registration_ticket,
                                            IotaBuffer* url_buffer,
                                            IotaBuffer* payload_buffer) {
  if (url_buffer == NULL || iota_buffer_is_null(url_buffer)) {
    return false;
  }
  if (!iota_buffer_append(url_buffer, (const uint8_t*)kRegistrationTicketsUrl,
                          strlen(kRegistrationTicketsUrl)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)registration_ticket,
                          strlen(registration_ticket)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)kFinalizeFragment,
                          strlen(kFinalizeFragment)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)kKeyParam,
                          strlen(kKeyParam)) ||
      !iota_buffer_append(url_buffer, (const uint8_t*)settings->oauth2_api_key,
                          strlen(settings->oauth2_api_key))) {
    return false;
  }
  return true;
}

// TODO(jmccullough): Move to common json code.
static bool json_strcmp_(const char* buf,
                         const jsmntok_t* tok,
                         const char* str) {
  if (tok->type != JSMN_STRING) {
    return false;
  }

  size_t len = tok->end - tok->start;

  return strncmp(buf + tok->start, str, len);
}

bool iota_weave_get_finalize_results(const IotaConstBuffer* result_json,
                                     IotaConstBuffer* auth_code) {
  if (auth_code == NULL) {
    return false;
  }
  // Initialize the buffer to null.
  *auth_code = iota_const_buffer(NULL, 0);

  // TODO(jmccullough): Move parsing to common json code.
  static const int kMaxTokens = 256;
  jsmntok_t tokens[kMaxTokens];
  jsmn_parser parser;

  jsmn_init(&parser);

  const uint8_t* json;
  size_t json_len;

  iota_const_buffer_get_bytes(result_json, &json, &json_len);

  int count =
      jsmn_parse(&parser, (const char*)json, json_len, tokens, kMaxTokens);
  if (count <= 0) {
    IOTA_LOG_ERROR("Failed to parse json\n");
    return false;
  }

  if (tokens[0].type != JSMN_OBJECT) {
    IOTA_LOG_ERROR("Expecting top-level object\n");
  }

  int robotCodeIndex = -1;
  for (int i = 0; i < count; ++i) {
// TODO(jmccullough): Move debug output to common json code.
#if 0
    IOTA_LOG_WARN("tok_type: %d parent: %d str: %.*s\n", tokens[i].type,
                  tokens[i].parent,
                  tokens[i].end - tokens[i].start,
                  (const char*)json + tokens[i].start);
#endif
    // Only compare top-level tokens.
    if ((tokens[i].parent == 0) &&
        (json_strcmp_((const char*)json, &tokens[i],
                      "robotAccountAuthorizationCode") == 0)) {
      robotCodeIndex = i;
    }

    if ((robotCodeIndex > 0) && (tokens[i].parent == robotCodeIndex) &&
        (tokens[i].type == JSMN_STRING)) {
      *auth_code = iota_const_buffer(json + tokens[i].start,
                                     tokens[i].end - tokens[i].start);
    }
  }

  return !iota_const_buffer_is_null(auth_code);
}
