// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/gen/goog_device.h"

#include "iota/json_parser.h"

#include "gtest/gtest.h"

extern "C" {

// Declaration into the goog_device.c implementation.
IotaStatus GoogDevice_SetConfig_Params_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    GoogDevice_SetConfig_Params* obj);

}  // extern "C"

IotaStatus get_device_config(const char* json_str,
                             GoogDevice_SetConfig_Params* params) {
  IotaConstBuffer json_buf =
      iota_const_buffer((const uint8_t*)json_str, strlen(json_str));

  IotaJsonContext json_ctx;
  IotaStatus status = iota_tokenize_json(&json_ctx, &json_buf);

  if (!iota_status_is_success(status)) {
    return status;
  }

  int parent_token = 0;

  return GoogDevice_SetConfig_Params_jsmn_decode_(&json_ctx, parent_token,
                                                  params);
}

static void reset_params(GoogDevice_SetConfig_Params* params) {
  params->location[0] = '\0';
  params->name[0] = '\0';
  params->description[0] = '\0';
}

namespace iota {
namespace testing {
namespace {

TEST(GoogDeviceTest, ParseDevice_ValidInput) {
  const char device_input[] =
      R"'({"name" : "fireball generator",
          "description" : "Generates giant fireballs on demand",
          "location" : "The Emerald City"})'";

  GoogDevice_SetConfig_Params params;
  reset_params(&params);

  ASSERT_EQ(kIotaStatusSuccess, get_device_config(device_input, &params));

  EXPECT_STREQ("The Emerald City", params.location);
  EXPECT_STREQ("fireball generator", params.name);
  EXPECT_STREQ("Generates giant fireballs on demand", params.description);
}

TEST(GoogDeviceTest, ParseDevice_EmptyInput) {
  GoogDevice_SetConfig_Params params;
  reset_params(&params);

  ASSERT_EQ(kIotaStatusMissingRequiredKey, get_device_config(
                                               R"'({})'", &params));
}

TEST(GoogDeviceTest, ParseDevice_MissingField) {
  const char device_input[] =
      R"'({"name" : "fireball generator", "location" : "The Emerald City"})'";

  GoogDevice_SetConfig_Params params;
  reset_params(&params);

  ASSERT_EQ(kIotaStatusMissingRequiredKey,
            get_device_config(device_input, &params));
}

TEST(GoogDeviceTest, ParseDevice_EmptyButValidValues) {
  const char device_input[] =
      R"'({"name" : "fireball generator",
          "description" : "",
          "location" : ""})'";

  GoogDevice_SetConfig_Params params;
  reset_params(&params);

  ASSERT_EQ(kIotaStatusSuccess, get_device_config(device_input, &params));

  EXPECT_STREQ("", params.location);
  EXPECT_STREQ("fireball generator", params.name);
  EXPECT_STREQ("", params.description);
}

TEST(GoogDeviceTest, ParseDevice_StringTooLong) {
  char device_input_format[] =
      R"'({"name" : "fireball generator", "location" : "", "description" : "%s"})'";

  char description[800];
  for (size_t i = 0; i < sizeof(description); ++i) {
    description[i] = 'A' + (i % 26);
  }
  description[sizeof(description) - 1] = '\0';

  char buffer[sizeof(description) + sizeof(device_input_format)];

  snprintf(buffer, sizeof(buffer), device_input_format, description);

  GoogDevice_SetConfig_Params params;
  reset_params(&params);

  ASSERT_EQ(kIotaStatusBufferTooSmall, get_device_config(buffer, &params));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
