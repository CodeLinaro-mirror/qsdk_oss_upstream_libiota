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

// Test that the maps code generation produces correct code by exercising
// some standard traits.

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include <string>

#include "iota/schema/traits/goog_brightness_maps.h"
#include "iota/schema/traits/goog_color_xy_maps.h"
#include "iota/schema/traits/goog_device_maps.h"
#include "iota/schema/traits/goog_on_off_maps.h"

#include "test/schema/include/traits/test_simple_arrays.h"

namespace iota {
namespace testing {

class MapsTest : public ::testing::Test {};

void device_state_on_change_(GoogDevice_State* self, void* data) {
  *(bool*)data = true;
}

void brightness_state_on_change_(GoogBrightness_State* self, void* data) {
  *(bool*)data = true;
}

void onoff_state_on_change_(GoogOnOff_State* self, void* data) {
  *(bool*)data = true;
}

void color_xy_state_on_change_(GoogColorXy_State* self, void* data) {
  *(bool*)data = true;
}

TEST_F(MapsTest, FloatBasics) {
  GoogBrightness_State* state = GoogBrightness_State_create(NULL, NULL);

  EXPECT_FALSE(IOTA_MAP_HAS(state, brightness));
  IOTA_MAP_SET(state, brightness, 1.0);
  EXPECT_TRUE(IOTA_MAP_HAS(state, brightness));
  EXPECT_EQ(IOTA_MAP_GET(state, brightness), 1.0);

  IOTA_MAP_DEL(state, brightness);
  EXPECT_FALSE(IOTA_MAP_HAS(state, brightness));
  EXPECT_EQ(IOTA_MAP_GET(state, brightness), 0.0);

  IOTA_MAP_SET(state, brightness, 1.0);
  EXPECT_TRUE(IOTA_MAP_HAS(state, brightness));
  EXPECT_EQ(IOTA_MAP_GET(state, brightness), 1.0);

  IOTA_MAP_SET(state, brightness, 0.0);
  EXPECT_TRUE(IOTA_MAP_HAS(state, brightness));
  EXPECT_EQ(IOTA_MAP_GET(state, brightness), 0.0);

  GoogBrightness_State_destroy(state);
}

TEST_F(MapsTest, FloatOnChange) {
  bool on_change_called = false;
  GoogBrightness_State* state = GoogBrightness_State_create(
      brightness_state_on_change_, &on_change_called);

  IOTA_MAP_SET(state, brightness, 1.0);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, brightness, 1.0);
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, brightness, 0.0);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, brightness, 0.0);
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, brightness);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, brightness);
  EXPECT_FALSE(on_change_called);

  GoogBrightness_State_destroy(state);
}

TEST_F(MapsTest, EnumBasics) {
  GoogOnOff_State* state = GoogOnOff_State_create(NULL, NULL);

  EXPECT_FALSE(IOTA_MAP_HAS(state, state));
  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_ON);
  EXPECT_TRUE(IOTA_MAP_HAS(state, state));
  EXPECT_EQ(IOTA_MAP_GET(state, state), GoogOnOff_ON_OFF_STATE_ON);

  IOTA_MAP_DEL(state, state);
  EXPECT_FALSE(IOTA_MAP_HAS(state, state));
  EXPECT_EQ(IOTA_MAP_GET(state, state), GoogOnOff_ON_OFF_STATE_UNKNOWN);

  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_ON);
  EXPECT_TRUE(IOTA_MAP_HAS(state, state));
  EXPECT_EQ(IOTA_MAP_GET(state, state), GoogOnOff_ON_OFF_STATE_ON);

  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_OFF);
  EXPECT_TRUE(IOTA_MAP_HAS(state, state));
  EXPECT_EQ(IOTA_MAP_GET(state, state), GoogOnOff_ON_OFF_STATE_OFF);

  GoogOnOff_State_destroy(state);
}

TEST_F(MapsTest, EnumOnChange) {
  bool on_change_called = false;
  GoogOnOff_State* state = GoogOnOff_State_create(onoff_state_on_change_,
                                                 &on_change_called);

  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_ON);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_ON);
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_OFF);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, state, GoogOnOff_ON_OFF_STATE_OFF);
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, state);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, state);
  EXPECT_FALSE(on_change_called);

  GoogOnOff_State_destroy(state);
}

TEST_F(MapsTest, StringBasics) {
  GoogDevice_State* state = GoogDevice_State_create(NULL, NULL);

  EXPECT_FALSE(IOTA_MAP_HAS(state, name));
  IOTA_MAP_SET(state, name, "DEVICE_NAME");
  EXPECT_TRUE(IOTA_MAP_HAS(state, name));
  EXPECT_STREQ(IOTA_MAP_GET(state, name), "DEVICE_NAME");

  IOTA_MAP_DEL(state, name);
  EXPECT_FALSE(IOTA_MAP_HAS(state, name));
  EXPECT_STREQ(IOTA_MAP_GET(state, name), "");

  IOTA_MAP_SET(state, name, "DEVICE_NAME_2");
  EXPECT_TRUE(IOTA_MAP_HAS(state, name));
  EXPECT_STREQ(IOTA_MAP_GET(state, name), "DEVICE_NAME_2");

  std::string long_name = std::string(GoogDevice_State_SIZEOF_NAME - 2, 'a');
  size_t len = IOTA_MAP_SET(state, name, long_name.c_str());
  EXPECT_EQ(len, (size_t)GoogDevice_State_SIZEOF_NAME - 2);
  EXPECT_STREQ(IOTA_MAP_GET(state, name), long_name.c_str());

  std::string max_name = std::string(GoogDevice_State_SIZEOF_NAME - 1, 'b');
  len = IOTA_MAP_SET(state, name, max_name.c_str());
  EXPECT_EQ(len, (size_t)GoogDevice_State_SIZEOF_NAME - 1);
  EXPECT_STREQ(IOTA_MAP_GET(state, name), max_name.c_str());

  std::string overlong_name = std::string(GoogDevice_State_SIZEOF_NAME, 'c');
  len = IOTA_MAP_SET(state, name, overlong_name.c_str());
  EXPECT_EQ(len, (size_t)GoogDevice_State_SIZEOF_NAME - 1);
  EXPECT_STREQ(IOTA_MAP_GET(state, name),
               std::string(GoogDevice_State_SIZEOF_NAME - 1, 'c').c_str());

  GoogDevice_State_destroy(state);
}

TEST_F(MapsTest, StringOnChange) {
  bool on_change_called = false;
  GoogDevice_State* state = GoogDevice_State_create(
      device_state_on_change_, &on_change_called);

  IOTA_MAP_SET(state, name, "DEVICE_NAME");
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, name, "DEVICE_NAME");
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, name, "DEVICE_NAME2");
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(state, name, "DEVICE_NAME");
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, name);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, name);
  EXPECT_FALSE(on_change_called);

  std::string long_name(GoogDevice_State_SIZEOF_NAME - 2, 'a');
  on_change_called = false;
  IOTA_MAP_SET(state, name, long_name.c_str());
  EXPECT_TRUE(on_change_called);

  std::string max_name(GoogDevice_State_SIZEOF_NAME - 1, 'a');
  on_change_called = false;
  IOTA_MAP_SET(state, name, max_name.c_str());
  EXPECT_TRUE(on_change_called);

  std::string overlong_name(GoogDevice_State_SIZEOF_NAME, 'a');
  on_change_called = false;
  IOTA_MAP_SET(state, name, overlong_name.c_str());
  EXPECT_FALSE(on_change_called);

  GoogDevice_State_destroy(state);
}

TEST_F(MapsTest, NestedMapBasics) {
  GoogColorXy_State* state = GoogColorXy_State_create(NULL, NULL);

  EXPECT_FALSE(IOTA_MAP_HAS(state, color_setting));
  // Sets on a nested map don't take a value parameter, they just mark the
  // nested map as present.
  IOTA_MAP_SET(state, color_setting);
  EXPECT_TRUE(IOTA_MAP_HAS(state, color_setting));

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(state, color_setting);

  EXPECT_FALSE(IOTA_MAP_HAS(color_setting, color_x));
  EXPECT_FALSE(IOTA_MAP_HAS(color_setting, color_y));

  IOTA_MAP_DEL(state, color_setting);
  EXPECT_FALSE(IOTA_MAP_HAS(state, color_setting));
  IOTA_MAP_SET(color_setting, color_x, 1.0);
  EXPECT_TRUE(IOTA_MAP_HAS(color_setting, color_x));
  EXPECT_TRUE(IOTA_MAP_HAS(state, color_setting));

  IOTA_MAP_DEL(color_setting, color_x);
  EXPECT_FALSE(IOTA_MAP_HAS(color_setting, color_x));
  EXPECT_TRUE(IOTA_MAP_HAS(state, color_setting));

  GoogColorXy_State_destroy(state);
}

TEST_F(MapsTest, NestedMapOnChange) {
  bool on_change_called = false;
  GoogColorXy_State* state = GoogColorXy_State_create(color_xy_state_on_change_,
                                                      &on_change_called);

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(state, color_setting);

  on_change_called = false;
  IOTA_MAP_SET(state, color_setting);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(color_setting, color_x, 1.0);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(color_setting, color_x);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(color_setting, color_x);
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, color_setting);
  EXPECT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(state, color_setting);
  EXPECT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(color_setting, color_x, 1.0);
  EXPECT_TRUE(on_change_called);

  GoogColorXy_State_destroy(state);
}

TEST_F(MapsTest, MapArrayBasics) {
  TestSimpleArrays_State* state = TestSimpleArrays_State_create(NULL, NULL);

  // By default the data_list is not present.
  EXPECT_FALSE(IOTA_MAP_HAS(state, data_list));

  // The SET call marks it as present, but at this point it should still be a
  // zero length array.
  IOTA_MAP_SET(state, data_list);
  EXPECT_TRUE(IOTA_MAP_HAS(state, data_list));

  TestSimpleArrays_SomeData_Array* data_list = IOTA_MAP_GET(state, data_list);
  EXPECT_EQ(data_list->count, 0u);
  EXPECT_TRUE(data_list->items == NULL);

  // DEL on the data_list should mark it as no longer present.
  IOTA_MAP_DEL(state, data_list);
  EXPECT_FALSE(IOTA_MAP_HAS(state, data_list));

  // Our previous pointer to the data_list is still valid (DEL only marked it
  // as not present in the parent map).
  TestSimpleArrays_SomeData_Array_resize(data_list, 3);
  EXPECT_EQ(data_list->count, 3u);
  EXPECT_TRUE(data_list->items != NULL);

  // Resizing it should mark it as present.
  EXPECT_TRUE(IOTA_MAP_HAS(state, data_list));

  for (int i = 0; i < 3; i++) {
    EXPECT_FALSE(IOTA_MAP_HAS(data_list->items[i], one_nested_data));

    TestSimpleArrays_SomeNestedData* nested_data = NULL;
    nested_data = IOTA_MAP_GET(data_list->items[i], one_nested_data);
    IOTA_MAP_SET(nested_data, one_nested_int, 10 * i);
    EXPECT_EQ(IOTA_MAP_GET(nested_data, one_nested_int), (size_t)(10 * i));

    EXPECT_TRUE(IOTA_MAP_HAS(data_list->items[i], one_nested_data));
  }

  // Poking data into the items should have marked the whole array as present.
  EXPECT_TRUE(IOTA_MAP_HAS(state, data_list));

  // Resizing to zero should mark it as not present.
  TestSimpleArrays_SomeData_Array_resize(data_list, 0);
  EXPECT_FALSE(IOTA_MAP_HAS(state, data_list));
  EXPECT_EQ(data_list->count, 0u);
  EXPECT_TRUE(data_list->items == NULL);

  // Destroy should free the array.
  TestSimpleArrays_SomeData_Array_resize(data_list, 3);
  TestSimpleArrays_State_destroy(state);
}

}  // namespace testing
}  // namespace iota
