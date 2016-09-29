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

// Test that the maps code generation produces correct JSON encode/decode
// routines by exercising some standard traits.

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include <string>

#include "iota/trait/gen/goog_color_xy_maps.h"
#include "iota/trait/gen/goog_device_maps.h"
#include "test/buffer_util.h"

namespace iota {
namespace testing {

class MapsJsonTest : public ::testing::Test {};

TEST_F(MapsJsonTest, StringEncodeTest) {
  GoogDevice_State_Map device_state;
  GoogDevice_State_Map_init(&device_state, NULL, NULL);

  TestBuffer result(1024);
  GoogDevice_State_Map_to_json(&device_state, &result.buf());
  ASSERT_EQ("{}", result.ToString());

  IOTA_MAP_SET(&device_state, name, "NAME");
  IOTA_MAP_SET(&device_state, description, "DESCRIPTION");
  IOTA_MAP_SET(&device_state, location, "LOCATION");
  IOTA_MAP_SET(&device_state, serial_number, "SERIAL_NUMBER");
  IOTA_MAP_SET(&device_state, hardware_id, "HARDWARE_ID");
  IOTA_MAP_SET(&device_state, firmware_version, "FIRMWARE_VERSION");

  result.reset();
  GoogDevice_State_Map_to_json(&device_state, &result.buf());

  ASSERT_EQ("{\"name\":\"NAME\",\"location\":\"LOCATION\","
            "\"description\":\"DESCRIPTION\","
            "\"serialNumber\":\"SERIAL_NUMBER\","
            "\"hardwareId\":\"HARDWARE_ID\","
            "\"firmwareVersion\":\"FIRMWARE_VERSION\"}",
            result.ToString());
}

TEST_F(MapsJsonTest, NestedMapEncodeTest) {
  GoogColorXy_State_Map colorxy_state;
  GoogColorXy_State_Map_init(&colorxy_state, NULL, NULL);

  GoogColorXy_ColorCoordinate_Map* color_setting = &IOTA_MAP_GET(
      &colorxy_state, color_setting);
  GoogColorXy_ColorCoordinate_Map* color_cap_red = &IOTA_MAP_GET(
      &colorxy_state, color_cap_red);
  GoogColorXy_ColorCoordinate_Map* color_cap_green = &IOTA_MAP_GET(
      &colorxy_state, color_cap_green);
  GoogColorXy_ColorCoordinate_Map* color_cap_blue = &IOTA_MAP_GET(
      &colorxy_state, color_cap_blue);

  TestBuffer result(1024);
  GoogColorXy_State_Map_to_json(&colorxy_state, &result.buf());
  ASSERT_EQ("{}", result.ToString());

  IOTA_MAP_SET(color_setting, color_x, 0.33);
  IOTA_MAP_SET(color_setting, color_y, 0.66);

  result.reset();
  GoogColorXy_State_Map_to_json(&colorxy_state, &result.buf());
  ASSERT_EQ("{\"colorSetting\":{\"colorY\":0.660000,\"colorX\":0.330000}}",
            result.ToString());

  IOTA_MAP_DEL(color_setting, color_x);
  result.reset();
  GoogColorXy_State_Map_to_json(&colorxy_state, &result.buf());
  ASSERT_EQ("{\"colorSetting\":{\"colorY\":0.660000}}",
            result.ToString());

  IOTA_MAP_DEL(&colorxy_state, color_setting);
  result.reset();
  GoogColorXy_State_Map_to_json(&colorxy_state, &result.buf());
  ASSERT_EQ("{}", result.ToString());

  IOTA_MAP_SET(color_cap_red, color_y, 0.1);
  IOTA_MAP_SET(color_cap_red, color_x, 0.2);
  IOTA_MAP_SET(color_cap_green, color_y, 0.3);
  IOTA_MAP_SET(color_cap_green, color_x, 0.4);
  IOTA_MAP_SET(color_cap_blue, color_y, 0.5);
  IOTA_MAP_SET(color_cap_blue, color_x, 0.6);
  IOTA_MAP_SET(color_setting, color_y, 0.7);
  IOTA_MAP_SET(color_setting, color_x, 0.8);
  result.reset();
  GoogColorXy_State_Map_to_json(&colorxy_state, &result.buf());
  ASSERT_EQ("{\"colorCapRed\":{\"colorY\":0.100000,\"colorX\":0.200000},"
            "\"colorCapGreen\":{\"colorY\":0.300000,\"colorX\":0.400000},"
            "\"colorCapBlue\":{\"colorY\":0.500000,\"colorX\":0.600000},"
            "\"colorSetting\":{\"colorY\":0.700000,\"colorX\":0.800000}}",
            result.ToString());
}

TEST_F(MapsJsonTest, StringDecodeTest) {
  GoogDevice_SetConfig_Params_Map params;
  GoogDevice_SetConfig_Params_Map_init(&params, NULL, NULL);

  TestBuffer json(
      "{\"name\": \"DEVICE_NAME\","
      "\"description\": \"DEVICE_DESCRIPTION\"}");

  IotaStatus status = GoogDevice_SetConfig_Params_Map_update_from_json(
      &params, &json.const_buf());
  ASSERT_EQ(status, kIotaStatusSuccess);

  ASSERT_TRUE(IOTA_MAP_HAS(&params, name));
  ASSERT_TRUE(IOTA_MAP_HAS(&params, description));
  ASSERT_FALSE(IOTA_MAP_HAS(&params, location));

  ASSERT_STREQ(IOTA_MAP_GET(&params, name), "DEVICE_NAME");
  ASSERT_STREQ(IOTA_MAP_GET(&params, description), "DEVICE_DESCRIPTION");
}

TEST_F(MapsJsonTest, NestedMapDecodeTest) {
  GoogColorXy_State_Map colorxy_state;
  GoogColorXy_State_Map_init(&colorxy_state, NULL, NULL);

  GoogColorXy_ColorCoordinate_Map* color_setting = &IOTA_MAP_GET(
      &colorxy_state, color_setting);
  GoogColorXy_ColorCoordinate_Map* color_cap_red = &IOTA_MAP_GET(
      &colorxy_state, color_cap_red);
  GoogColorXy_ColorCoordinate_Map* color_cap_green = &IOTA_MAP_GET(
      &colorxy_state, color_cap_green);
  GoogColorXy_ColorCoordinate_Map* color_cap_blue = &IOTA_MAP_GET(
      &colorxy_state, color_cap_blue);

  TestBuffer json(
      "{\"colorCapRed\":{\"colorY\":0.1,\"colorX\":0.2},"
      "\"colorCapGreen\":{\"colorY\":0.3,\"colorX\":0.4},"
      "\"colorCapBlue\":{\"colorY\":0.5,\"colorX\":0.6},"
      "\"colorSetting\":{\"colorY\":0.7,\"colorX\":0.8}}");

  IotaStatus status = GoogColorXy_State_Map_update_from_json(
      &colorxy_state, &json.const_buf());
  ASSERT_EQ(status, kIotaStatusSuccess);

  ASSERT_TRUE(IOTA_MAP_HAS(color_cap_red, color_y));
  ASSERT_TRUE(IOTA_MAP_HAS(color_cap_red, color_x));
  ASSERT_TRUE(IOTA_MAP_HAS(color_cap_green, color_y));
  ASSERT_TRUE(IOTA_MAP_HAS(color_cap_green, color_x));
  ASSERT_TRUE(IOTA_MAP_HAS(color_cap_blue, color_y));
  ASSERT_TRUE(IOTA_MAP_HAS(color_cap_blue, color_x));
  ASSERT_TRUE(IOTA_MAP_HAS(color_setting, color_y));
  ASSERT_TRUE(IOTA_MAP_HAS(color_setting, color_x));

  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_cap_red, color_y), 0.1);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_cap_red, color_x), 0.2);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_cap_green, color_y), 0.3);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_cap_green, color_x), 0.4);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_cap_blue, color_y), 0.5);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_cap_blue, color_x), 0.6);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_y), 0.7);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_x), 0.8);
}

TEST_F(MapsJsonTest, NestedMapOptionalDecodeTest) {
  GoogColorXy_SetConfig_Params_Map params;
  GoogColorXy_SetConfig_Params_Map_init(&params, NULL, NULL);

  GoogColorXy_ColorCoordinate_Map* color_setting = &IOTA_MAP_GET(
      &params, color_setting);

  TestBuffer json(
      "{\"colorSetting\":{\"colorY\":0.7,\"colorX\":0.8}}");

  IotaStatus status = GoogColorXy_SetConfig_Params_Map_update_from_json(
      &params, &json.const_buf());
  ASSERT_EQ(status, kIotaStatusSuccess);

  ASSERT_TRUE(IOTA_MAP_HAS(&params, color_setting));
  ASSERT_TRUE(IOTA_MAP_HAS(color_setting, color_y));
  ASSERT_TRUE(IOTA_MAP_HAS(color_setting, color_x));
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_y), 0.7);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_x), 0.8);

  // Reset the map and the json text, and try again with empty params.
  GoogColorXy_SetConfig_Params_Map_init(&params, NULL, NULL);
  json = TestBuffer("{}");

  status = GoogColorXy_SetConfig_Params_Map_update_from_json(
      &params, &json.const_buf());
  ASSERT_EQ(status, kIotaStatusSuccess);

  ASSERT_FALSE(IOTA_MAP_HAS(&params, color_setting));
  ASSERT_FALSE(IOTA_MAP_HAS(color_setting, color_y));
  ASSERT_FALSE(IOTA_MAP_HAS(color_setting, color_x));
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_y), 0.0);
  ASSERT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_x), 0.0);
}

}  // namespace testing
}  // namespace iota
