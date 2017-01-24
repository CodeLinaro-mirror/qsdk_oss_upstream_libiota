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

#include "iota/schema/traits/goog_color_xy_maps.h"
#include "iota/schema/traits/goog_device_maps.h"
#include "test/schema/include/traits/test_simple_arrays_maps.h"
#include "test/buffer_util.h"

namespace iota {
namespace testing {

class MapsJsonTest : public ::testing::Test {};

TEST_F(MapsJsonTest, StringEncodeTest) {
  GoogDevice_State* device_state = GoogDevice_State_create(NULL, NULL);

  TestBuffer result(1024);
  GoogDevice_State_to_json(device_state, &result.buf());
  EXPECT_EQ("{}", result.ToString());

  IOTA_MAP_SET(device_state, name, "NAME");
  IOTA_MAP_SET(device_state, description, "DESCRIPTION");
  IOTA_MAP_SET(device_state, location, "LOCATION");
  IOTA_MAP_SET(device_state, serial_number, "SERIAL_NUMBER");
  IOTA_MAP_SET(device_state, hardware_id, "HARDWARE_ID");
  IOTA_MAP_SET(device_state, firmware_version, "FIRMWARE_VERSION");

  result.reset();
  GoogDevice_State_to_json(device_state, &result.buf());

  EXPECT_EQ(
      "{\"name\":\"NAME\",\"location\":\"LOCATION\","
      "\"description\":\"DESCRIPTION\","
      "\"serialNumber\":\"SERIAL_NUMBER\","
      "\"hardwareId\":\"HARDWARE_ID\","
      "\"firmwareVersion\":\"FIRMWARE_VERSION\"}",
      result.ToString());

  GoogDevice_State_destroy(device_state);
}

TEST_F(MapsJsonTest, NestedMapEncodeTest) {
  GoogColorXy_State* colorxy_state = GoogColorXy_State_create(NULL, NULL);

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(colorxy_state, color_setting);
  GoogColorXy_ColorCoordinate* color_cap_red =
      IOTA_MAP_GET(colorxy_state, color_cap_red);
  GoogColorXy_ColorCoordinate* color_cap_green =
      IOTA_MAP_GET(colorxy_state, color_cap_green);
  GoogColorXy_ColorCoordinate* color_cap_blue =
      IOTA_MAP_GET(colorxy_state, color_cap_blue);

  TestBuffer result(1024);
  GoogColorXy_State_to_json(colorxy_state, &result.buf());
  EXPECT_EQ("{}", result.ToString());

  IOTA_MAP_SET(color_setting, color_x, 0.33);
  IOTA_MAP_SET(color_setting, color_y, 0.66);

  result.reset();
  GoogColorXy_State_to_json(colorxy_state, &result.buf());
  EXPECT_EQ("{\"colorSetting\":{\"colorY\":0.660000,\"colorX\":0.330000}}",
            result.ToString());

  IOTA_MAP_DEL(color_setting, color_x);
  result.reset();
  GoogColorXy_State_to_json(colorxy_state, &result.buf());
  EXPECT_EQ("{\"colorSetting\":{\"colorY\":0.660000}}", result.ToString());

  IOTA_MAP_DEL(colorxy_state, color_setting);
  result.reset();
  GoogColorXy_State_to_json(colorxy_state, &result.buf());
  EXPECT_EQ("{}", result.ToString());

  IOTA_MAP_SET(color_cap_red, color_y, 0.1);
  IOTA_MAP_SET(color_cap_red, color_x, 0.2);
  IOTA_MAP_SET(color_cap_green, color_y, 0.3);
  IOTA_MAP_SET(color_cap_green, color_x, 0.4);
  IOTA_MAP_SET(color_cap_blue, color_y, 0.5);
  IOTA_MAP_SET(color_cap_blue, color_x, 0.6);
  IOTA_MAP_SET(color_setting, color_y, 0.7);
  IOTA_MAP_SET(color_setting, color_x, 0.8);
  result.reset();
  GoogColorXy_State_to_json(colorxy_state, &result.buf());
  EXPECT_EQ(
      "{\"colorCapRed\":{\"colorY\":0.100000,\"colorX\":0.200000},"
      "\"colorCapGreen\":{\"colorY\":0.300000,\"colorX\":0.400000},"
      "\"colorCapBlue\":{\"colorY\":0.500000,\"colorX\":0.600000},"
      "\"colorSetting\":{\"colorY\":0.700000,\"colorX\":0.800000}}",
      result.ToString());

  GoogColorXy_State_destroy(colorxy_state);
}

TEST_F(MapsJsonTest, ArrayEncodeTest) {
  TestSimpleArrays_State* state = TestSimpleArrays_State_create(NULL, NULL);

  TestBuffer result(1024);
  TestSimpleArrays_State_to_json(state, &result.buf());
  EXPECT_EQ("{}", result.ToString());
  result.reset();

  TestSimpleArrays_SomeData* some_data = NULL;
  TestSimpleArrays_SomeNestedData* nested_data = NULL;
  some_data = IOTA_MAP_GET(state, one_data);
  nested_data = IOTA_MAP_GET(some_data, one_nested_data);

  IOTA_MAP_SET(nested_data, one_nested_int, 10);
  IOTA_MAP_SET(nested_data, one_nested_string, "nested-data");
  TestSimpleArrays_State_to_json(state, &result.buf());
  EXPECT_EQ(
      "{\"oneData\":{\"oneNestedData\":"
      "{\"oneNestedInt\":10,\"oneNestedString\":\"nested-data\"}}}",
      result.ToString());
  result.reset();

  TestSimpleArrays_SomeData_Array* some_data_array = NULL;
  TestSimpleArrays_SomeNestedData_Array* nested_data_array = NULL;
  some_data_array = IOTA_MAP_GET(state, data_list);
  TestSimpleArrays_SomeData_Array_resize(some_data_array, 3);

  for (uint32_t i = 0; i < some_data_array->count; ++i) {
    nested_data = IOTA_MAP_GET(some_data_array->items[i], one_nested_data);
    nested_data_array = IOTA_MAP_GET(some_data_array->items[i], nested_data_list);
    IOTA_MAP_SET(nested_data, one_nested_int, i*10);
    IOTA_MAP_SET(nested_data, one_nested_string, "nested-array");
    TestSimpleArrays_SomeNestedData_Array_resize(nested_data_array, 1);
  }

  TestSimpleArrays_State_to_json(state, &result.buf());
  EXPECT_EQ(
      "{\"oneData\":{\"oneNestedData\":{\"oneNestedInt\":10,"
      "\"oneNestedString\":\"nested-data\"}},\"dataList\":"
      "[{\"oneNestedData\":{\"oneNestedInt\":0,\"oneNestedString\":"
      "\"nested-array\"},\"nestedDataList\":[{}]},{\"oneNestedData\":"
      "{\"oneNestedInt\":10,\"oneNestedString\":\"nested-array\"},"
      "\"nestedDataList\":[{}]},{\"oneNestedData\":{\"oneNestedInt\":20,"
      "\"oneNestedString\":\"nested-array\"},\"nestedDataList\":[{}]}]}",
      result.ToString());
  result.reset();

  IOTA_MAP_SET(nested_data_array->items[0], one_nested_int, 100);

  TestSimpleArrays_State_to_json(state, &result.buf());
  EXPECT_EQ(
      "{\"oneData\":{\"oneNestedData\":{\"oneNestedInt\":10,"
      "\"oneNestedString\":\"nested-data\"}},\"dataList\":"
      "[{\"oneNestedData\":{\"oneNestedInt\":0,\"oneNestedString\":"
      "\"nested-array\"},\"nestedDataList\":[{}]},{\"oneNestedData\":"
      "{\"oneNestedInt\":10,\"oneNestedString\":\"nested-array\"},"
      "\"nestedDataList\":[{}]},{\"oneNestedData\":{\"oneNestedInt\":20,"
      "\"oneNestedString\":\"nested-array\"},\"nestedDataList\":"
      "[{\"oneNestedInt\":100}]}]}",
      result.ToString());
  result.reset();

  TestSimpleArrays_State_destroy(state);
}

TEST_F(MapsJsonTest, StringDecodeTest) {
  GoogDevice_SetConfig_Params* params =
      GoogDevice_SetConfig_Params_create(NULL, NULL);

  TestBuffer json(
      "{\"name\": \"DEVICE_NAME\","
      "\"description\": \"DEVICE_DESCRIPTION\"}");

  IotaStatus status =
      GoogDevice_SetConfig_Params_update_from_json(params, &json.const_buf());
  EXPECT_EQ(status, kIotaStatusSuccess);

  EXPECT_TRUE(IOTA_MAP_HAS(params, name));
  EXPECT_TRUE(IOTA_MAP_HAS(params, description));
  EXPECT_FALSE(IOTA_MAP_HAS(params, location));

  EXPECT_STREQ(IOTA_MAP_GET(params, name), "DEVICE_NAME");
  EXPECT_STREQ(IOTA_MAP_GET(params, description), "DEVICE_DESCRIPTION");

  GoogDevice_SetConfig_Params_destroy(params);
}

TEST_F(MapsJsonTest, NestedMapDecodeTest) {
  GoogColorXy_State* colorxy_state = GoogColorXy_State_create(NULL, NULL);

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(colorxy_state, color_setting);
  GoogColorXy_ColorCoordinate* color_cap_red =
      IOTA_MAP_GET(colorxy_state, color_cap_red);
  GoogColorXy_ColorCoordinate* color_cap_green =
      IOTA_MAP_GET(colorxy_state, color_cap_green);
  GoogColorXy_ColorCoordinate* color_cap_blue =
      IOTA_MAP_GET(colorxy_state, color_cap_blue);

  TestBuffer json(
      "{\"colorCapRed\":{\"colorY\":0.1,\"colorX\":0.2},"
      "\"colorCapGreen\":{\"colorY\":0.3,\"colorX\":0.4},"
      "\"colorCapBlue\":{\"colorY\":0.5,\"colorX\":0.6},"
      "\"colorSetting\":{\"colorY\":0.7,\"colorX\":0.8}}");

  IotaStatus status =
      GoogColorXy_State_update_from_json(colorxy_state, &json.const_buf());
  EXPECT_EQ(status, kIotaStatusSuccess);

  EXPECT_TRUE(IOTA_MAP_HAS(color_cap_red, color_y));
  EXPECT_TRUE(IOTA_MAP_HAS(color_cap_red, color_x));
  EXPECT_TRUE(IOTA_MAP_HAS(color_cap_green, color_y));
  EXPECT_TRUE(IOTA_MAP_HAS(color_cap_green, color_x));
  EXPECT_TRUE(IOTA_MAP_HAS(color_cap_blue, color_y));
  EXPECT_TRUE(IOTA_MAP_HAS(color_cap_blue, color_x));
  EXPECT_TRUE(IOTA_MAP_HAS(color_setting, color_y));
  EXPECT_TRUE(IOTA_MAP_HAS(color_setting, color_x));

  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_cap_red, color_y), 0.1);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_cap_red, color_x), 0.2);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_cap_green, color_y), 0.3);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_cap_green, color_x), 0.4);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_cap_blue, color_y), 0.5);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_cap_blue, color_x), 0.6);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_y), 0.7);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_x), 0.8);

  GoogColorXy_State_destroy(colorxy_state);
}

TEST_F(MapsJsonTest, NestedMapOptionalDecodeTest) {
  GoogColorXy_SetConfig_Params* params =
      GoogColorXy_SetConfig_Params_create(NULL, NULL);

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(params, color_setting);

  TestBuffer json(
      "{\"colorSetting\":{\"colorY\":0.7,\"colorX\":0.8}}");

  IotaStatus status =
      GoogColorXy_SetConfig_Params_update_from_json(params, &json.const_buf());
  EXPECT_EQ(status, kIotaStatusSuccess);

  EXPECT_TRUE(IOTA_MAP_HAS(params, color_setting));
  EXPECT_TRUE(IOTA_MAP_HAS(color_setting, color_y));
  EXPECT_TRUE(IOTA_MAP_HAS(color_setting, color_x));
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_y), 0.7);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_x), 0.8);

  // Reset the map and the json text, and try again with empty params.
  GoogColorXy_SetConfig_Params_init(params, NULL, NULL);
  json = TestBuffer("{}");

  status =
      GoogColorXy_SetConfig_Params_update_from_json(params, &json.const_buf());
  EXPECT_EQ(status, kIotaStatusSuccess);

  EXPECT_FALSE(IOTA_MAP_HAS(params, color_setting));
  EXPECT_FALSE(IOTA_MAP_HAS(color_setting, color_y));
  EXPECT_FALSE(IOTA_MAP_HAS(color_setting, color_x));
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_y), 0.0);
  EXPECT_FLOAT_EQ(IOTA_MAP_GET(color_setting, color_x), 0.0);

  GoogColorXy_SetConfig_Params_destroy(params);
}

TEST_F(MapsJsonTest, ArrayDecodeTest) {
  TestSimpleArrays_NestedParams_Params* params =
      TestSimpleArrays_NestedParams_Params_create(NULL, NULL);

  TestBuffer json(
      "{\"oneData\":{\"oneNestedData\":{\"oneNestedInt\":10,"
      "\"oneNestedString\":\"nested-data\"}},\"dataList\":"
      "[{\"oneNestedData\":{\"oneNestedInt\":0,\"oneNestedString\":"
      "\"nested-array\"},\"nestedDataList\":[{}]},{\"oneNestedData\":"
      "{\"oneNestedInt\":10,\"oneNestedString\":\"nested-array\"},"
      "\"nestedDataList\":[{}]},{\"oneNestedData\":{\"oneNestedInt\":20,"
      "\"oneNestedString\":\"nested-array\"},\"nestedDataList\":"
      "[{\"oneNestedInt\":100}]}]}");

  IotaStatus status = TestSimpleArrays_NestedParams_Params_update_from_json(
      params, &json.const_buf());
  EXPECT_EQ(status, kIotaStatusSuccess);

  EXPECT_TRUE(IOTA_MAP_HAS(params, one_data));
  EXPECT_TRUE(IOTA_MAP_HAS(params, data_list));

  TestSimpleArrays_SomeData* one_data = IOTA_MAP_GET(params, one_data);
  TestSimpleArrays_SomeData_Array* data_list = IOTA_MAP_GET(params, data_list);
  EXPECT_EQ(data_list->count, 3u);

  EXPECT_TRUE(IOTA_MAP_HAS(one_data, one_nested_data));
  EXPECT_FALSE(IOTA_MAP_HAS(one_data, nested_data_list));

  TestSimpleArrays_SomeNestedData* one_nested_data = IOTA_MAP_GET(one_data, one_nested_data);
  TestSimpleArrays_SomeNestedData_Array* nested_data_list = NULL;
  EXPECT_EQ(IOTA_MAP_GET(one_nested_data, one_nested_int), 10u);
  EXPECT_STREQ(IOTA_MAP_GET(one_nested_data, one_nested_string), "nested-data");

  for (uint32_t i = 0; i < data_list->count; i++) {
    EXPECT_TRUE(IOTA_MAP_HAS(data_list->items[i], one_nested_data));
    EXPECT_TRUE(IOTA_MAP_HAS(data_list->items[i], nested_data_list));

    one_nested_data = IOTA_MAP_GET(data_list->items[i], one_nested_data);
    nested_data_list = IOTA_MAP_GET(data_list->items[i], nested_data_list);

    EXPECT_TRUE(IOTA_MAP_HAS(one_nested_data, one_nested_int));
    EXPECT_TRUE(IOTA_MAP_HAS(one_nested_data, one_nested_string));
    EXPECT_EQ(IOTA_MAP_GET(one_nested_data, one_nested_int), i * 10);
    EXPECT_STREQ(IOTA_MAP_GET(one_nested_data, one_nested_string),
                 "nested-array");

    if (i != data_list->count - 1) {
      TestSimpleArrays_SomeNestedData_Array_resize(nested_data_list, 0);
    }
  }

  one_nested_data = nested_data_list->items[0];
  EXPECT_TRUE(IOTA_MAP_HAS(one_nested_data, one_nested_int));
  EXPECT_FALSE(IOTA_MAP_HAS(one_nested_data, one_nested_string));
  EXPECT_EQ(IOTA_MAP_GET(one_nested_data, one_nested_int), 100u);

  TestSimpleArrays_SomeNestedData_Array_resize(nested_data_list, 0);
  TestSimpleArrays_SomeData_Array_resize(data_list, 0);

  TestSimpleArrays_NestedParams_Params_init(params, NULL, NULL);
  json = TestBuffer("{}");

  status = TestSimpleArrays_NestedParams_Params_update_from_json(
      params, &json.const_buf());
  EXPECT_EQ(status, kIotaStatusSuccess);

  EXPECT_FALSE(IOTA_MAP_HAS(params, one_data));
  EXPECT_FALSE(IOTA_MAP_HAS(params, data_list));

  TestSimpleArrays_NestedParams_Params_destroy(params);
}

}  // namespace testing
}  // namespace iota
