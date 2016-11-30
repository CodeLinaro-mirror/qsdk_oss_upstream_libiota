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
#include "examples/common/devices/light.h"
#include "examples/common/utils.h"

#include "iota/log.h"
#include "iota/provider/daemon.h"
#include "iota/status.h"
#include "iota/version.h"

extern IotaStatus (*app_onoff_set_state)(GoogOnOff_OnOffState onoff);
extern IotaStatus (*app_dimmer_set_state)(float brightness);
extern IotaStatus (*app_color_xy_set_state)(float color_x, float color_y);
extern IotaStatus (*app_color_temp_set_state)(int32_t color_temp);

extern IotaDaemon* g_iota_daemon;
extern GoogLightDevice* g_light;

void example_light_onoff_set_state(GoogOnOff* on_off,
                                   GoogOnOff_OnOffState on_off_state) {
  bool is_light_on = (on_off_state == GoogOnOff_ON_OFF_STATE_ON);
  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)", (is_light_on ? '1' : '0'));
  IOTA_LOG_INFO(" =");
  IOTA_LOG_INFO("turning light %s", (is_light_on ? "on" : "off"));

  IotaStatus status = (app_onoff_set_state) ? app_onoff_set_state(on_off_state)
                                            : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set power switch state.");
    return;
  }
  IOTA_MAP_SET(GoogOnOff_get_state(on_off), state, on_off_state);
}

void example_light_dimmer_set_state(GoogBrightness* brightness,
                                    float brightness_state) {
  static const int kSteps = 10;
  char histogram[kSteps + 1];

  size_t max_step = brightness_state * (kSteps + 1);
  if (max_step > kSteps) {
    max_step = kSteps;
  }
  for (int i = 0; i < kSteps; ++i) {
    histogram[i] = (i < max_step ? '*' : ' ');
  }
  histogram[kSteps] = '\0';
  IOTA_LOG_INFO("Bright: |%s|", histogram);

  IotaStatus status = (app_dimmer_set_state)
                          ? app_dimmer_set_state(brightness_state)
                          : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set dimmer state.");
    return;
  }
  IOTA_MAP_SET(GoogBrightness_get_state(brightness), brightness,
               brightness_state);
}

void example_light_color_xy_set_state(GoogColorXy* color_xy,
                                      float color_x,
                                      float color_y) {
  IOTA_LOG_INFO("ColorXy * 100: (%i,%i)", (int)(color_x * 100),
                (int)(color_y * 100));
  IotaStatus status = (app_color_xy_set_state)
                          ? app_color_xy_set_state(color_x, color_y)
                          : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set color xy state.");
    return;
  }
  GoogColorXy_State* color_xy_state = GoogColorXy_get_state(color_xy);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_setting), color_x, color_x);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_setting), color_y, color_y);
}

void example_light_color_temp_set_state(GoogColorTemp* color_temp,
                                        int32_t new_color_temp) {
  IOTA_LOG_INFO("ColorTemp: %" PRId32, new_color_temp);
  IotaStatus status = (app_color_temp_set_state)
                          ? app_color_temp_set_state(new_color_temp)
                          : kIotaStatusSuccess;
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to set color temp state.");
    return;
  }
  IOTA_MAP_SET(GoogColorTemp_get_state(color_temp), color_temp, new_color_temp);
}

void example_light_color_mode_set_state(
    GoogColorMode* color_mode,
    GoogColorMode_ColorModeEnum color_mode_state) {
  IOTA_MAP_SET(GoogColorMode_get_state(color_mode), mode, color_mode_state);
  IOTA_LOG_INFO("ColorMode: %s",
                GoogColorMode_ColorModeEnum_value_to_str(color_mode_state));
}

// Checking if point (x, y) is inside triangle using barycentric coordinate
// system.
static bool is_point_enclosed_in_triangle_(
    GoogColorXy_State* state,
    GoogColorXy_ColorCoordinate* input_color_xy) {
  float color_x = IOTA_MAP_GET(input_color_xy, color_x),
        color_y = IOTA_MAP_GET(input_color_xy, color_y);
  float red_x = IOTA_MAP_GET(IOTA_MAP_GET(state, color_cap_red), color_x),
        red_y = IOTA_MAP_GET(IOTA_MAP_GET(state, color_cap_red), color_y);
  float green_x = IOTA_MAP_GET(IOTA_MAP_GET(state, color_cap_green), color_x),
        green_y = IOTA_MAP_GET(IOTA_MAP_GET(state, color_cap_green), color_y);
  float blue_x = IOTA_MAP_GET(IOTA_MAP_GET(state, color_cap_blue), color_x),
        blue_y = IOTA_MAP_GET(IOTA_MAP_GET(state, color_cap_blue), color_y);

  float denominator = ((green_y - blue_y) * (red_x - blue_x) +
                       (blue_x - green_x) * (red_y - blue_y));
  if (denominator == 0) {
    return false;
  }
  float a = ((green_y - blue_y) * (color_x - blue_x) +
             (blue_x - green_x) * (color_y - blue_y)) /
            denominator;
  float b = ((blue_y - red_y) * (color_x - blue_x) +
             (red_x - blue_x) * (color_y - blue_y)) /
            denominator;
  float c = 1 - a - b;

  return (0 <= a && a <= 1) && (0 <= b && b <= 1) && (0 <= c && c <= 1);
}

static float get_square_dist_between_points_(GoogColorXy_ColorCoordinate* p1,
                                             GoogColorXy_ColorCoordinate* p2) {
  float x1 = IOTA_MAP_GET(p1, color_x), y1 = IOTA_MAP_GET(p1, color_y);
  float x2 = IOTA_MAP_GET(p2, color_x), y2 = IOTA_MAP_GET(p2, color_y);

  return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

static bool is_point_between_points_(float p1, float p, float p2) {
  return (p1 <= p && p <= p2) || (p2 <= p && p <= p1);
}

static GoogColorXy_ColorCoordinate get_closest_point_in_segment_(
    GoogColorXy_ColorCoordinate* p1,
    GoogColorXy_ColorCoordinate* p2,
    GoogColorXy_ColorCoordinate* p) {
  float x0 = IOTA_MAP_GET(p, color_x), y0 = IOTA_MAP_GET(p, color_y);
  float x1 = IOTA_MAP_GET(p1, color_x), y1 = IOTA_MAP_GET(p1, color_y);
  float x2 = IOTA_MAP_GET(p2, color_x), y2 = IOTA_MAP_GET(p2, color_y);
  float foot_of_perpendicular_x, foot_of_perpendicular_y;
  if (x1 == x2) {
    foot_of_perpendicular_x = x1;
    foot_of_perpendicular_y = y0;
  } else if (y1 == y2) {
    foot_of_perpendicular_x = x0;
    foot_of_perpendicular_y = y1;
  } else {
    float a = (y2 - y1) / (x2 - x1);
    float b = -1;
    float c = y1 - x1 * a;

    float mid_value = (b * x0 - a * y0), mid_value2 = (a * a + b * b);
    foot_of_perpendicular_x = (b * mid_value - a * c) / mid_value2;
    foot_of_perpendicular_y = (a * -1 * mid_value - b * c) / mid_value2;
  }

  if (is_point_between_points_(x1, foot_of_perpendicular_x, x2) &&
      is_point_between_points_(y1, foot_of_perpendicular_y, y2)) {
    GoogColorXy_ColorCoordinate ret;
    GoogColorXy_ColorCoordinate_init(&ret, NULL, NULL);
    IOTA_MAP_SET(&ret, color_x, foot_of_perpendicular_x);
    IOTA_MAP_SET(&ret, color_y, foot_of_perpendicular_y);
    return ret;
  } else if (get_square_dist_between_points_(p, p1) <
             get_square_dist_between_points_(p, p2)) {
    return *p1;
  } else {
    return *p2;
  }
}

static GoogColorXy_ColorCoordinate get_interpolated_color_xy_(
    GoogColorXy_State* state,
    GoogColorXy_ColorCoordinate* input_color_xy) {
  GoogColorXy_ColorCoordinate min_point = get_closest_point_in_segment_(
      IOTA_MAP_GET(state, color_cap_red), IOTA_MAP_GET(state, color_cap_green),
      input_color_xy);

  float min_dist = get_square_dist_between_points_(input_color_xy, &min_point);

  GoogColorXy_ColorCoordinate cand_point = get_closest_point_in_segment_(
      IOTA_MAP_GET(state, color_cap_green), IOTA_MAP_GET(state, color_cap_blue),
      input_color_xy);
  float cand_dist =
      get_square_dist_between_points_(input_color_xy, &cand_point);
  if (min_dist > cand_dist) {
    min_dist = cand_dist;
    min_point = cand_point;
  }

  cand_point = get_closest_point_in_segment_(
      IOTA_MAP_GET(state, color_cap_red), IOTA_MAP_GET(state, color_cap_blue),
      input_color_xy);
  cand_dist = get_square_dist_between_points_(input_color_xy, &cand_point);
  if (min_dist > cand_dist) {
    min_dist = cand_dist;
    min_point = cand_point;
  }

  return min_point;
}

static IotaTraitCallbackStatus device_setconfig_(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* errors,
    void* user_data) {
  GoogDevice_State* device_state = GoogDevice_get_state(self);
  IOTA_MAP_COPY_IF(params, device_state, name);
  IOTA_MAP_COPY_IF(params, device_state, location);
  IOTA_MAP_COPY_IF(params, device_state, description);

  IotaDaemon* daemon = (IotaDaemon*)user_data;
  IotaStatus status = iota_daemon_write_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to save device state: %d\n", status);
  } else {
    if (IOTA_MAP_HAS(params, name)) {
      IOTA_LOG_INFO("Device Name set to %s", IOTA_MAP_GET(params, name));
    }
    if (IOTA_MAP_HAS(params, location)) {
      IOTA_LOG_INFO("Device Location set to %s",
                    IOTA_MAP_GET(params, location));
    }
    if (IOTA_MAP_HAS(params, description)) {
      IOTA_LOG_INFO("Device Description set to %s",
                    IOTA_MAP_GET(params, description));
    }
  }
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* error,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, state)) {
    IOTA_LOG_WARN("OnOff SetConfig missing state");
    return kIotaTraitCallbackStatusSuccess;
  }

  example_light_onoff_set_state(self, IOTA_MAP_GET(params, state));
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus dimmer_setconfig_(
    GoogBrightness* self,
    GoogBrightness_SetConfig_Params* params,
    GoogBrightness_SetConfig_Results* result,
    GoogBrightness_Errors* error,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, brightness)) {
    IOTA_LOG_WARN("Dimmer SetConfig missing brightness");
    return kIotaTraitCallbackStatusSuccess;
  }

  float target_brightness = IOTA_MAP_GET(params, brightness);
  IotaDevice* device = iota_daemon_get_device((IotaDaemon*)user_data);
  GoogLightDevice* light = (GoogLightDevice*)iota_device_get_interface(device);

  GoogOnOff* onoff = GoogLightDevice_get_power_switch(light);
  GoogOnOff_OnOffState onoff_state =
      IOTA_MAP_GET(GoogOnOff_get_state(onoff), state);

  if (target_brightness == 0 && onoff_state == GoogOnOff_ON_OFF_STATE_ON) {
    IOTA_LOG_INFO("Brightness is zero, turning light off.");
    example_light_onoff_set_state(onoff, GoogOnOff_ON_OFF_STATE_OFF);
  } else if (target_brightness != 0) {
    if (onoff_state == GoogOnOff_ON_OFF_STATE_OFF) {
      IOTA_LOG_INFO("Brightness is non-zero, turning light on.");
      example_light_onoff_set_state(onoff, GoogOnOff_ON_OFF_STATE_ON);
    }
    example_light_dimmer_set_state(self, target_brightness);
  }
  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus color_xy_setconfig_(
    GoogColorXy* self,
    GoogColorXy_SetConfig_Params* params,
    GoogColorXy_SetConfig_Results* results,
    GoogColorXy_Errors* error,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, color_setting)) {
    IOTA_LOG_WARN("ColorXy SetConfig missing color_setting");
    return kIotaTraitCallbackStatusSuccess;
  }

  GoogColorXy_State* state = GoogColorXy_get_state(self);

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(params, color_setting);
  float color_x = IOTA_MAP_GET(color_setting, color_x);
  float color_y = IOTA_MAP_GET(color_setting, color_y);

  if (!is_point_enclosed_in_triangle_(state, color_setting)) {
    IOTA_LOG_WARN(
        "ColorXy * 100: (%i, %i) not within RGB triangle, interpolating the "
        "value.",
        (int)(100 * color_x), (int)(100 * color_y));
    GoogColorXy_ColorCoordinate valid_color_setting =
        get_interpolated_color_xy_(state, color_setting);

    color_x = IOTA_MAP_GET(&valid_color_setting, color_x);
    color_y = IOTA_MAP_GET(&valid_color_setting, color_y);
  }

  example_light_color_xy_set_state(self, color_x, color_y);

  IotaDevice* device = iota_daemon_get_device((IotaDaemon*)user_data);
  GoogLightDevice* light = (GoogLightDevice*)iota_device_get_interface(device);
  example_light_color_mode_set_state(GoogLightDevice_get_color_mode(light),
                                     GoogColorMode_COLOR_MODE_ENUM_COLOR_XY);

  GoogOnOff* onoff = GoogLightDevice_get_power_switch(light);
  GoogOnOff_OnOffState onoff_state =
      IOTA_MAP_GET(GoogOnOff_get_state(onoff), state);
  if (onoff_state == GoogOnOff_ON_OFF_STATE_OFF) {
    IOTA_LOG_INFO("ColorXy value changed, turning light on.");
    example_light_onoff_set_state(onoff, GoogOnOff_ON_OFF_STATE_ON);
  }

  return kIotaTraitCallbackStatusSuccess;
}

static IotaTraitCallbackStatus color_temp_setconfig_(
    GoogColorTemp* self,
    GoogColorTemp_SetConfig_Params* params,
    GoogColorTemp_SetConfig_Results* results,
    GoogColorTemp_Errors* error,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, color_temp)) {
    IOTA_LOG_WARN("ColorTemp SetConfig missing color_temp");
    return kIotaTraitCallbackStatusSuccess;
  }

  GoogColorTemp_State* state = GoogColorTemp_get_state(self);
  int32_t min_color_temp = IOTA_MAP_GET(state, min_color_temp);
  int32_t max_color_temp = IOTA_MAP_GET(state, max_color_temp);
  int32_t color_temp = IOTA_MAP_GET(params, color_temp);

  if (color_temp < min_color_temp || color_temp > max_color_temp) {
    IOTA_LOG_WARN("ColorTemp: %" PRId32 " out of specified bounds", color_temp);
    *error = GoogColorTemp_ERROR_VALUE_OUT_OF_RANGE;
    return kIotaTraitCallbackStatusFailure;
  }

  example_light_color_temp_set_state(self, color_temp);

  IotaDevice* device = iota_daemon_get_device((IotaDaemon*)user_data);
  GoogLightDevice* light = (GoogLightDevice*)iota_device_get_interface(device);
  example_light_color_mode_set_state(GoogLightDevice_get_color_mode(light),
                                     GoogColorMode_COLOR_MODE_ENUM_COLOR_TEMP);

  GoogOnOff* onoff = GoogLightDevice_get_power_switch(light);
  GoogOnOff_OnOffState onoff_state =
      IOTA_MAP_GET(GoogOnOff_get_state(onoff), state);
  if (onoff_state == GoogOnOff_ON_OFF_STATE_OFF) {
    IOTA_LOG_INFO("ColorTemp value changed, turning light on.");
    example_light_onoff_set_state(onoff, GoogOnOff_ON_OFF_STATE_ON);
  }
  return kIotaTraitCallbackStatusSuccess;
}

void example_light_configure(GoogLightDevice* light,
                             IotaDaemon* daemon,
                             const char* name) {
  // Set default device configuration.
  GoogDevice* device_trait = GoogLightDevice_get_device(light);
  GoogDevice_set_callbacks(
      device_trait, daemon,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  IotaStatus status = iota_daemon_read_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  IOTA_MAP_SET_DEFAULT(device_state, name, name);
  IOTA_MAP_SET_DEFAULT(device_state, description, "Iota Example Light Device");

  IOTA_MAP_SET(device_state, hardware_id, "123456789");
  IOTA_MAP_SET(device_state, serial_number, "1");
  // The firmware version should start with your version number and end with
  // 'libiota IOTA_VERSION_STRING' as shown below.
  IOTA_MAP_SET(device_state, firmware_version, "libiota " IOTA_VERSION_STRING);

  // Set default power switch configuration.
  GoogOnOff* onoff_trait = GoogLightDevice_get_power_switch(light);
  GoogOnOff_set_callbacks(
      onoff_trait, daemon,
      (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  example_light_onoff_set_state(onoff_trait, GoogOnOff_ON_OFF_STATE_ON);

  // Set default brightness configuration, if it exists.
  GoogBrightness* brightness_trait = GoogLightDevice_get_dimmer(light);
  if (brightness_trait) {
    GoogBrightness_set_callbacks(
        brightness_trait, daemon,
        (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});
    example_light_dimmer_set_state(brightness_trait, 0.5);
  }

  // Set default color mode configuration, if it exists.
  GoogColorMode* color_mode_trait = GoogLightDevice_get_color_mode(light);
  if (color_mode_trait) {
    example_light_color_mode_set_state(color_mode_trait,
                                       GoogColorMode_COLOR_MODE_ENUM_COLOR_XY);
  }

  // Set default color xy configuration, if it exists.
  GoogColorXy* color_xy_trait = GoogLightDevice_get_color_xy(light);
  if (color_xy_trait) {
    GoogColorXy_set_callbacks(
        color_xy_trait, daemon,
        (GoogColorXy_Handlers){.set_config = &color_xy_setconfig_});
    GoogColorXy_State* color_xy_state = GoogColorXy_get_state(color_xy_trait);
    example_light_color_xy_set_state(color_xy_trait, 0.31, 0.32);
    IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_red), color_x, 0.64);
    IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_red), color_y, 0.33);
    IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_green), color_x, 0.30);
    IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_green), color_y, 0.60);
    IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_blue), color_x, 0.15);
    IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_blue), color_y, 0.06);
  }

  // Set default color temp configuration, if it exists.
  GoogColorTemp* color_temp_trait = GoogLightDevice_get_color_temp(light);
  if (color_temp_trait) {
    GoogColorTemp_set_callbacks(
        color_temp_trait, daemon,
        (GoogColorTemp_Handlers){.set_config = &color_temp_setconfig_});
    GoogColorTemp_State* color_temp_state =
        GoogColorTemp_get_state(color_temp_trait);
    example_light_color_temp_set_state(color_temp_trait, 370);
    IOTA_MAP_SET(color_temp_state, min_color_temp, 153);
    IOTA_MAP_SET(color_temp_state, max_color_temp, 500);
  }
}

static void example_set_power_switch_callback_(void* context) {
  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light);
  example_light_onoff_set_state(power_switch, (GoogOnOff_OnOffState)context);
}

int32_t example_light_update_power_switch_with_status(int32_t argc,
                                                      char** argv) {
  if (!g_iota_daemon) {
    IOTA_LOG_ERROR("Daemon not initialized");
    return -1;
  }

  if (!g_light) {
    IOTA_LOG_ERROR("Light not initialized");
    return -1;
  }

  if (argc != 2) {
    IOTA_LOG_INFO("Expected on / off state");
    return -1;
  }

  GoogOnOff_OnOffState onoff_state;
  if (!strcasecmp(argv[1], "on")) {
    onoff_state = GoogOnOff_ON_OFF_STATE_ON;
  } else if (!strcasecmp(argv[1], "off")) {
    onoff_state = GoogOnOff_ON_OFF_STATE_OFF;
  } else {
    IOTA_LOG_INFO("Invalid power switch state");
    return -1;
  }

  if (iota_daemon_queue_application_job) {
    iota_daemon_queue_application_job(
        g_iota_daemon, example_set_power_switch_callback_, (void*)onoff_state);
  }

  return 0;
}

void example_light_update_power_switch_cli(int argc, char** argv) {
  example_light_update_power_switch_with_status(argc, argv);
}
