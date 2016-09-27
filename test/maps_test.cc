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

#include "iota/trait/gen/goog_brightness_maps.h"
#include "iota/trait/gen/goog_color_xy_maps.h"
#include "iota/trait/gen/goog_device_maps.h"
#include "iota/trait/gen/goog_on_off_maps.h"

namespace iota {
namespace testing {

class MapsTest : public ::testing::Test {};

void device_state_on_change_(GoogDevice_State_Map *self, void* data) {
  *(bool*)data = true;
}

void brightness_state_on_change_(GoogBrightness_State_Map *self, void* data) {
  *(bool*)data = true;
}

void onoff_state_on_change_(GoogOnOff_State_Map *self, void* data) {
  *(bool*)data = true;
}

void color_xy_state_on_change_(GoogColorXy_State_Map *self, void* data) {
  *(bool*)data = true;
}

TEST_F(MapsTest, FloatBasics) {
  GoogBrightness_State_Map state;
  GoogBrightness_State_Map_init(&state, NULL, NULL);

  ASSERT_FALSE(IOTA_MAP_HAS(&state, brightness));
  IOTA_MAP_SET(&state, brightness, 1.0);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, brightness));
  ASSERT_EQ(IOTA_MAP_GET(&state, brightness), 1.0);

  IOTA_MAP_DEL(&state, brightness);
  ASSERT_FALSE(IOTA_MAP_HAS(&state, brightness));
  ASSERT_EQ(IOTA_MAP_GET(&state, brightness), 0.0);

  IOTA_MAP_SET(&state, brightness, 1.0);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, brightness));
  ASSERT_EQ(IOTA_MAP_GET(&state, brightness), 1.0);

  IOTA_MAP_SET(&state, brightness, 0.0);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, brightness));
  ASSERT_EQ(IOTA_MAP_GET(&state, brightness), 0.0);
}

TEST_F(MapsTest, FloatOnChange) {
  bool on_change_called = false;
  GoogBrightness_State_Map state;
  GoogBrightness_State_Map_init(&state, brightness_state_on_change_,
                                &on_change_called);

  IOTA_MAP_SET(&state, brightness, 1.0);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, brightness, 1.0);
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, brightness, 0.0);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, brightness, 0.0);
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, brightness);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, brightness);
  ASSERT_FALSE(on_change_called);
}

TEST_F(MapsTest, EnumBasics) {
  GoogOnOff_State_Map state;
  GoogOnOff_State_Map_init(&state, NULL, NULL);

  ASSERT_FALSE(IOTA_MAP_HAS(&state, state));
  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_ON);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, state));
  ASSERT_EQ(IOTA_MAP_GET(&state, state), GoogOnOff_ON_OFF_STATE_ON);

  IOTA_MAP_DEL(&state, state);
  ASSERT_FALSE(IOTA_MAP_HAS(&state, state));
  ASSERT_EQ(IOTA_MAP_GET(&state, state), GoogOnOff_ON_OFF_STATE_UNKNOWN);

  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_ON);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, state));
  ASSERT_EQ(IOTA_MAP_GET(&state, state), GoogOnOff_ON_OFF_STATE_ON);

  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_OFF);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, state));
  ASSERT_EQ(IOTA_MAP_GET(&state, state), GoogOnOff_ON_OFF_STATE_OFF);
}

TEST_F(MapsTest, EnumOnChange) {
  bool on_change_called = false;
  GoogOnOff_State_Map state;
  GoogOnOff_State_Map_init(&state, onoff_state_on_change_, &on_change_called);

  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_ON);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_ON);
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_OFF);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, state, GoogOnOff_ON_OFF_STATE_OFF);
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, state);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, state);
  ASSERT_FALSE(on_change_called);
}

TEST_F(MapsTest, StringBasics) {
  GoogDevice_State_Map state;
  GoogDevice_State_Map_init(&state, NULL, NULL);

  ASSERT_FALSE(IOTA_MAP_HAS(&state, name));
  IOTA_MAP_SET(&state, name, "DEVICE_NAME");
  ASSERT_TRUE(IOTA_MAP_HAS(&state, name));
  ASSERT_STREQ(IOTA_MAP_GET(&state, name), "DEVICE_NAME");

  IOTA_MAP_DEL(&state, name);
  ASSERT_FALSE(IOTA_MAP_HAS(&state, name));
  ASSERT_STREQ(IOTA_MAP_GET(&state, name), "");

  IOTA_MAP_SET(&state, name, "DEVICE_NAME_2");
  ASSERT_TRUE(IOTA_MAP_HAS(&state, name));
  ASSERT_STREQ(IOTA_MAP_GET(&state, name), "DEVICE_NAME_2");

  std::string long_name = std::string(GoogDevice_State_SIZEOF_NAME - 2, 'a');
  size_t len = IOTA_MAP_SET(&state, name, long_name.c_str());
  ASSERT_EQ(len, (size_t)GoogDevice_State_SIZEOF_NAME - 2);
  ASSERT_STREQ(IOTA_MAP_GET(&state, name), long_name.c_str());

  std::string max_name = std::string(GoogDevice_State_SIZEOF_NAME - 1, 'b');
  len = IOTA_MAP_SET(&state, name, max_name.c_str());
  ASSERT_EQ(len, (size_t)GoogDevice_State_SIZEOF_NAME - 1);
  ASSERT_STREQ(IOTA_MAP_GET(&state, name), max_name.c_str());

  std::string overlong_name = std::string(GoogDevice_State_SIZEOF_NAME, 'c');
  len = IOTA_MAP_SET(&state, name, overlong_name.c_str());
  ASSERT_EQ(len, (size_t)GoogDevice_State_SIZEOF_NAME - 1);
  ASSERT_STREQ(IOTA_MAP_GET(&state, name),
               std::string(GoogDevice_State_SIZEOF_NAME - 1, 'c').c_str());
}

TEST_F(MapsTest, StringOnChange) {
  bool on_change_called = false;
  GoogDevice_State_Map state;
  GoogDevice_State_Map_init(&state, device_state_on_change_, &on_change_called);

  IOTA_MAP_SET(&state, name, "DEVICE_NAME");
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, name, "DEVICE_NAME");
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, name, "DEVICE_NAME2");
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(&state, name, "DEVICE_NAME");
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, name);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, name);
  ASSERT_FALSE(on_change_called);

  std::string long_name(GoogDevice_State_SIZEOF_NAME - 2, 'a');
  on_change_called = false;
  IOTA_MAP_SET(&state, name, long_name.c_str());
  ASSERT_TRUE(on_change_called);

  std::string max_name(GoogDevice_State_SIZEOF_NAME - 1, 'a');
  on_change_called = false;
  IOTA_MAP_SET(&state, name, max_name.c_str());
  ASSERT_TRUE(on_change_called);

  std::string overlong_name(GoogDevice_State_SIZEOF_NAME, 'a');
  on_change_called = false;
  IOTA_MAP_SET(&state, name, overlong_name.c_str());
  ASSERT_FALSE(on_change_called);
}

TEST_F(MapsTest, NestedMapBasics) {
  GoogColorXy_State_Map state;
  GoogColorXy_State_Map_init(&state, NULL, NULL);

  ASSERT_FALSE(IOTA_MAP_HAS(&state, color_setting));
  // Sets on a nested map don't take a value parameter, they just mark the
  // nested map as present.
  IOTA_MAP_SET(&state, color_setting);
  ASSERT_TRUE(IOTA_MAP_HAS(&state, color_setting));

  GoogColorXy_ColorCoordinate_Map* color_setting =
      &IOTA_MAP_GET(&state, color_setting);

  ASSERT_FALSE(IOTA_MAP_HAS(color_setting, color_x));
  ASSERT_FALSE(IOTA_MAP_HAS(color_setting, color_y));

  IOTA_MAP_DEL(&state, color_setting);
  ASSERT_FALSE(IOTA_MAP_HAS(&state, color_setting));
  IOTA_MAP_SET(color_setting, color_x, 1.0);
  ASSERT_TRUE(IOTA_MAP_HAS(color_setting, color_x));
  ASSERT_TRUE(IOTA_MAP_HAS(&state, color_setting));

  IOTA_MAP_DEL(color_setting, color_x);
  ASSERT_FALSE(IOTA_MAP_HAS(color_setting, color_x));
  ASSERT_TRUE(IOTA_MAP_HAS(&state, color_setting));
}

TEST_F(MapsTest, NestedMapOnChange) {
  bool on_change_called = false;
  GoogColorXy_State_Map state;
  GoogColorXy_State_Map_init(&state, color_xy_state_on_change_,
                               &on_change_called);

  GoogColorXy_ColorCoordinate_Map* color_setting =
      &IOTA_MAP_GET(&state, color_setting);

  on_change_called = false;
  IOTA_MAP_SET(&state, color_setting);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(color_setting, color_x, 1.0);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(color_setting, color_x);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(color_setting, color_x);
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, color_setting);
  ASSERT_TRUE(on_change_called);

  on_change_called = false;
  IOTA_MAP_DEL(&state, color_setting);
  ASSERT_FALSE(on_change_called);

  on_change_called = false;
  IOTA_MAP_SET(color_setting, color_x, 1.0);
  ASSERT_TRUE(on_change_called);
}

}  // namespace testing
}  // namespace iota
