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

  IotaJsonValue json_value = iota_json_object_callback(
      GoogDevice_State_Map_json_encode_callback, &device_state);

  TestBuffer result(1024);
  iota_json_encode_value(&json_value, &result.buf());
  ASSERT_EQ("{}", result.ToString());

  result.reset();
  IOTA_MAP_SET(&device_state, name, "NAME");
  IOTA_MAP_SET(&device_state, description, "DESCRIPTION");
  IOTA_MAP_SET(&device_state, location, "LOCATION");
  IOTA_MAP_SET(&device_state, serial_number, "SERIAL_NUMBER");
  IOTA_MAP_SET(&device_state, hardware_id, "HARDWARE_ID");
  IOTA_MAP_SET(&device_state, firmware_version, "FIRMWARE_VERSION");
  iota_json_encode_value(&json_value, &result.buf());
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

  IotaJsonValue json_value = iota_json_object_callback(
      GoogColorXy_State_Map_json_encode_callback, &colorxy_state);

  TestBuffer result(1024);
  iota_json_encode_value(&json_value, &result.buf());
  ASSERT_EQ("{}", result.ToString());

  IOTA_MAP_SET(color_setting, color_x, 0.33);
  IOTA_MAP_SET(color_setting, color_y, 0.66);

  result.reset();
  iota_json_encode_value(&json_value, &result.buf());
  ASSERT_EQ("{\"colorSetting\":{\"colorY\":0.660000,\"colorX\":0.330000}}",
            result.ToString());

  result.reset();
  IOTA_MAP_DEL(color_setting, color_x);
  iota_json_encode_value(&json_value, &result.buf());
  ASSERT_EQ("{\"colorSetting\":{\"colorY\":0.660000}}",
            result.ToString());

  result.reset();
  IOTA_MAP_DEL(&colorxy_state, color_setting);
  iota_json_encode_value(&json_value, &result.buf());
  ASSERT_EQ("{}", result.ToString());

  result.reset();
  IOTA_MAP_SET(color_cap_red, color_y, 0.1);
  IOTA_MAP_SET(color_cap_red, color_x, 0.2);
  IOTA_MAP_SET(color_cap_green, color_y, 0.3);
  IOTA_MAP_SET(color_cap_green, color_x, 0.4);
  IOTA_MAP_SET(color_cap_blue, color_y, 0.5);
  IOTA_MAP_SET(color_cap_blue, color_x, 0.6);
  IOTA_MAP_SET(color_setting, color_y, 0.7);
  IOTA_MAP_SET(color_setting, color_x, 0.8);
  iota_json_encode_value(&json_value, &result.buf());
  ASSERT_EQ("{\"colorCapRed\":{\"colorY\":0.100000,\"colorX\":0.200000},"
            "\"colorCapGreen\":{\"colorY\":0.300000,\"colorX\":0.400000},"
            "\"colorCapBlue\":{\"colorY\":0.500000,\"colorX\":0.600000},"
            "\"colorSetting\":{\"colorY\":0.700000,\"colorX\":0.800000}}",
            result.ToString());
}

}  // namespace testing
}  // namespace iota
