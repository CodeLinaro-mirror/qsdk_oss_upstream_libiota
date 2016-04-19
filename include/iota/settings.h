// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_SETTINGS_H_
#define LIBIOTA_INCLUDE_IOTA_SETTINGS_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  const char* oauth2_api_key;
  const char* oauth2_client_id;
  const char* oauth2_client_secret;

  const char* oauth2_refresh_token;
} IotaSettings;

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_SETTINGS_H_
