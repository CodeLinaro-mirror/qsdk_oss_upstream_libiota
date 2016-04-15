// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave.h"

#include "src/json_encoder.h"
#include "src/log.h"

bool iota_weave_build_registration_ticket(const IotaSettings* settings,
                                          const IotaDevice* device,
                                          const char* registration_ticket,
                                          IotaBuffer* url_buffer,
                                          IotaBuffer* payload_buffer) {
  static const char kRegistrationTicketsUrl[] =
      "/clouddevices/v1/registrationTickets/";
  static const char kKeyParam[] = "?key=";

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

  static const char kOauthClientId[] = "oauthClientId";

  // TODO(jmccullough): deviceDraft.
  IotaJsonObjectPair values[] = {
      iota_json_object_pair(kOauthClientId,
                            iota_json_string(settings->oauth2_client_id)),
  };

  IotaJsonObject registration_object =
      iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

  return iota_json_encode_object(&registration_object, payload_buffer);
}
