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

#ifndef LIBIOTA_EXAMPLES_COMMON_DEVICES_LIGHT_H_
#define LIBIOTA_EXAMPLES_COMMON_DEVICES_LIGHT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/daemon.h"
#include "iota/schema/interfaces/goog_light_device.h"
#include <inttypes.h>

/**
 * Sets the default state of every trait. The 'name' parameter will be used to
 * set the 'name' field in the device trait.
 */
void example_light_configure(GoogLightDevice* light,
                             IotaDaemon* daemon,
                             const char* name);

/**
 * The following *_set_state functions set the internal state of the trait
 * variable to the state provided. The application must implement the
 * corresponding extern function to get a callback when the state change occurs.
 * If that callback returns a failure, this function will not set the state of
 * the trait.
 *
 * Ex. The example_light_onoff_set_state function will call app_onoff_set_state,
 * which the application might use to turn an LED on or off. On success, the
 * state of the GoogOnOff trait will be set; on failure, it will not be set.
 */
void example_light_onoff_set_state(GoogOnOff* on_off,
                                   GoogOnOff_OnOffState on_off_state);

void example_light_dimmer_set_state(GoogBrightness* brightness,
                                    float brightness_state);

void example_light_color_mode_set_state(GoogColorMode* color_mode,
                                        GoogColorMode_ColorModeEnum mode);

void example_light_color_xy_set_state(GoogColorXy* color_xy,
                                      float color_x,
                                      float color_y);

void example_light_color_temp_set_state(GoogColorTemp* color_temp,
                                        int32_t new_color_temp);

int32_t example_light_update_power_switch_with_status(int32_t argc,
                                                      const char** argv);

void example_light_update_power_switch_cli(int argc, const char** argv);
#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_EXAMPLES_COMMON_DEVICES_LIGHT_H_
