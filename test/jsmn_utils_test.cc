// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "src/jsmn_utils.h"
#include "test/buffer_util.h"

namespace iota {
namespace testing {
namespace {

TEST(JsonParserTest, EscapedJson) {
  TestBuffer escaped_json(R"'("{
      \"kind\":\"weave#notification\",
      \"type\":\"COMMAND_CREATED\",
      \"commandId\":\"COMMAND_ID\",
      \"deviceId\":\"DEVICE_ID\",
      \"command\":{
          \"kind\":\"weave#command\",
          \"id\":\"COMMAND_ID\",
          \"deviceId\":\"DEVICE_ID\",
          \"creatorEmail\":\"user@example.com\",
          \"component\":\"power\",
          \"name\":\"onOff.setConfig\",
          \"parameters\":{
              \"state\":\"off\"},
          \"state\":\"queued\",
          \"error\":{
              \"arguments\":[]},
          \"creationTimeMs\":\"1463771128153\",
          \"expirationTimeMs\":\"1463771428153\",
          \"expirationTimeoutMs\":\"300000\"}}"
    )'");
  jsmntok_t token = {JSMN_PRIMITIVE, 0, (short int)escaped_json.size()};
  char dest[1024];

  iota_json_copy_and_unescape(&escaped_json.const_buf(), &token, dest,
                              sizeof(dest));

  std::string expected_unescaped_json(R"'("{
      "kind":"weave#notification",
      "type":"COMMAND_CREATED",
      "commandId":"COMMAND_ID",
      "deviceId":"DEVICE_ID",
      "command":{
          "kind":"weave#command",
          "id":"COMMAND_ID",
          "deviceId":"DEVICE_ID",
          "creatorEmail":"user@example.com",
          "component":"power",
          "name":"onOff.setConfig",
          "parameters":{
              "state":"off"},
          "state":"queued",
          "error":{
              "arguments":[]},
          "creationTimeMs":"1463771128153",
          "expirationTimeMs":"1463771428153",
          "expirationTimeoutMs":"300000"}}"
    )'");

  EXPECT_EQ(expected_unescaped_json, dest);
}

TEST(JsonParserTest, VanillaJson) {
  TestBuffer vanilla_json(R"'("{
      "kind":"weave#notification",
      "type":"COMMAND_CREATED",
      "commandId":"COMMAND_ID",
      "deviceId":"DEVICE_ID",
      "command":{
          "kind":"weave#command",
          "id":"COMMAND_ID",
          "deviceId":"DEVICE_ID",
          "creatorEmail":"user@example.com",
          "component":"power",
          "name":"onOff.setConfig",
          "parameters":{
              "state":"off"},
          "state":"queued",
          "error":{
              "arguments":[]},
          "creationTimeMs":"1463771128153",
          "expirationTimeMs":"1463771428153",
          "expirationTimeoutMs":"300000"}}"
    )'");
  jsmntok_t token = {JSMN_PRIMITIVE, 0, (short int)vanilla_json.size()};
  char dest[1024];

  iota_json_copy_and_unescape(&vanilla_json.const_buf(), &token, dest,
                              sizeof(dest));

  std::string expected_unescaped_json(R"'("{
      "kind":"weave#notification",
      "type":"COMMAND_CREATED",
      "commandId":"COMMAND_ID",
      "deviceId":"DEVICE_ID",
      "command":{
          "kind":"weave#command",
          "id":"COMMAND_ID",
          "deviceId":"DEVICE_ID",
          "creatorEmail":"user@example.com",
          "component":"power",
          "name":"onOff.setConfig",
          "parameters":{
              "state":"off"},
          "state":"queued",
          "error":{
              "arguments":[]},
          "creationTimeMs":"1463771128153",
          "expirationTimeMs":"1463771428153",
          "expirationTimeoutMs":"300000"}}"
    )'");

  EXPECT_EQ(expected_unescaped_json, dest);
}

TEST(JsonParserTest, NonJson) {
  TestBuffer buffer("just a regular string");
  jsmntok_t token = {JSMN_PRIMITIVE, 0, (short int)buffer.size()};
  char dest[1024];

  iota_json_copy_and_unescape(&buffer.const_buf(), &token, dest, sizeof(dest));

  std::string expected_unescaped_json("just a regular string");

  EXPECT_EQ(expected_unescaped_json, dest);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
