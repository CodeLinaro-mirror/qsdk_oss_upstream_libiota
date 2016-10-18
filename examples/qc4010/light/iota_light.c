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

#include "examples/qc4010/common/dev_framework.h"
#include <inttypes.h>

#include "iota/alloc.h"
#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/schema/traits/goog_device.h"
#include "iota/schema/interfaces/goog_light_device.h"
#include "iota/version.h"

#include "platform/qc4010/daemon.h"

#include "base.h"
#include "qcom_cli.h"
#include "qcom_system.h"
#include "targaddrs.h"

#include "threadx/tx_api.h"

static GoogLightDevice* g_light_ = NULL;

// Iota light specific CLI commands and handlers.
static A_INT32 cli_update_power_switch_(A_INT32 argc, A_CHAR* argv[]);

console_cmd_t iota_light_cli_commands[] = {
    {.name = (A_CHAR*)"iota-update-power-switch",
     .description =
         (A_CHAR*)"iota-update-power_switch <\"on\"/\"off\">: change the "
                  "power switch state to on or off",
     .execute = cli_update_power_switch_},
};

/** Sets the on off trait state. */
static void set_power_switch_(GoogOnOff_OnOffState on_off_state) {
  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");

  IOTA_LOG_INFO("turning light %s",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));

  GoogOnOff* power_switch = GoogLightDevice_get_power_switch(g_light_);
  IOTA_MAP_SET(GoogOnOff_get_state(power_switch), state, on_off_state);
}

/** Shows brightness value as a historgram with 10 levels */
static void show_brightness_histogram_(float brightness) {
  static const int kSteps = 10;
  char histogram[kSteps + 1];

  size_t max_step = brightness * (kSteps + 1);
  if (max_step > kSteps) {
    max_step = kSteps;
  }
  for (int i = 0; i < kSteps; ++i) {
    histogram[i] = (i < max_step ? '*' : ' ');
  }
  histogram[kSteps] = '\0';

  IOTA_LOG_INFO("Bright: |%s|", histogram);
}

/** Sets the brightness level */
static void dimmer_set_state_(float brightness_value) {
  show_brightness_histogram_(brightness_value);

  GoogBrightness* brightness_trait = GoogLightDevice_get_dimmer(g_light_);
  IOTA_MAP_SET(GoogBrightness_get_state(brightness_trait), brightness,
               brightness_value);
}

static void color_xy_set_state_(GoogColorXy* color_xy,
                                float new_color_x,
                                float new_color_y) {
  GoogColorXy_State* state = GoogColorXy_get_state(color_xy);
  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(state, color_setting);
  IOTA_MAP_SET(color_setting, color_x, new_color_x);
  IOTA_MAP_SET(color_setting, color_y, new_color_y);
  IOTA_LOG_INFO("ColorXy * 100: (%i, %i)",
                (int)(100 * IOTA_MAP_GET(color_setting, color_x)),
                (int)(100 * IOTA_MAP_GET(color_setting, color_y)));
}

static void color_temp_set_state_(GoogColorTemp* color_temp,
                                  int32_t new_color_temp) {
  IOTA_MAP_SET(GoogColorTemp_get_state(color_temp), color_temp, new_color_temp);
  IOTA_LOG_INFO("ColorTemp: %" PRId32, new_color_temp);
}

static void color_mode_set_state_(
    GoogColorMode* color_mode,
    GoogColorMode_ColorModeEnum color_mode_state) {
  IOTA_MAP_SET(GoogColorMode_get_state(color_mode), mode, color_mode_state);
  IOTA_LOG_INFO("ColorMode: %s",
                GoogColorMode_ColorModeEnum_value_to_str(color_mode_state));
}

/**
 * Handles the GoogDevice.SetConfig trait callback. The libiota framework
 * handles all serialization and deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 * @param user_data is the callers context.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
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

  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;
  IotaStatus status = iota_daemon_write_device_state(daemon, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Error saving device state: %d\n", status);
  }

  return kIotaTraitCallbackStatusSuccess;
}

/**
 * Handles the GoogOnOff.SetConfig trait callback.  The libiota framework
 * handles all serialization and deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
static IotaTraitCallbackStatus onoff_setconfig_(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, state)) {
    IOTA_LOG_WARN("OnOff SetConfig missing state");
    return kIotaTraitCallbackStatusSuccess;
  }

  set_power_switch_(IOTA_MAP_GET(params, state));
  return kIotaTraitCallbackStatusSuccess;
}

/**
 * Handles the GoogBrightness.SetConfig trait callback.  The
 * libiota framework handles all serialization and
 * deserialization.
 *
 * @param params specifies the received parameters.
 * @param result allows for a (currently empty) result to be populated.
 * @param errors allows for a (currently empty) error message to be populated.
 *
 * If the return value is kIotaTraitCallbackStatusSuccess, the handler is deemed
 * a success.  If the return value is kIotaTraitCallbackStatusFailure, the
 * handler is deemed a failure.
 */
static IotaTraitCallbackStatus dimmer_setconfig_(
    GoogBrightness* self,
    GoogBrightness_SetConfig_Params* params,
    GoogBrightness_SetConfig_Results* result,
    GoogBrightness_Errors* errors,
    void* user_data) {
  if (!IOTA_MAP_HAS(params, brightness)) {
    IOTA_LOG_WARN("Dimmer SetConfig missing brightness");
    return kIotaTraitCallbackStatusSuccess;
  }
  float target_brightness = IOTA_MAP_GET(params, brightness);

  GoogOnOff* on_off = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_OnOffState on_off_state =
      IOTA_MAP_GET(GoogOnOff_get_state(on_off), state);

  if (target_brightness == 0 && on_off_state == GoogOnOff_ON_OFF_STATE_ON) {
    IOTA_LOG_INFO("Brightness is zero, turning light off.");
    set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);

  } else if (target_brightness != 0) {
    if (on_off_state == GoogOnOff_ON_OFF_STATE_OFF) {
      IOTA_LOG_INFO("Brightness is non-zero, turning light on.");
      set_power_switch_(GoogOnOff_ON_OFF_STATE_ON);
    }
    dimmer_set_state_(target_brightness);
  }

  return kIotaTraitCallbackStatusSuccess;
}

// Checking if point (x, y) is inside triangle using barycentric coordinate
// system.
static bool is_enclosed_(GoogColorXy_State* state,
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

static GoogColorXy_ColorCoordinate get_close_points_in_triangle_(
    GoogColorXy_ColorCoordinate* p1,
    GoogColorXy_ColorCoordinate* p2,
    GoogColorXy_ColorCoordinate* p) {
  float x0 = IOTA_MAP_GET(p, color_x), y0 = IOTA_MAP_GET(p, color_y);
  float x1 = IOTA_MAP_GET(p1, color_x), y1 = IOTA_MAP_GET(p1, color_y);
  float x2 = IOTA_MAP_GET(p2, color_x), y2 = IOTA_MAP_GET(p2, color_y);
  float a = (y2 - y1) / (x2 - x1);
  float b = -1;
  float c = y1 - x1 * a;

  float x = (b * (b * x0 - a * y0) - a * c) / (a * a + b * b);
  float y = (a * (-b * x0 + a * y0) - b * c) / (a * a + b * b);

  if (is_point_between_points_(x1, x, x2) &&
      is_point_between_points_(y1, y, y2)) {
    GoogColorXy_ColorCoordinate ret;
    GoogColorXy_ColorCoordinate_init(&ret, NULL, NULL);
    IOTA_MAP_SET(&ret, color_x, x);
    IOTA_MAP_SET(&ret, color_y, y);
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
  GoogColorXy_ColorCoordinate min_point = get_close_points_in_triangle_(
      IOTA_MAP_GET(state, color_cap_red), IOTA_MAP_GET(state, color_cap_green),
      input_color_xy);

  float min_dist = get_square_dist_between_points_(input_color_xy, &min_point);

  GoogColorXy_ColorCoordinate cand_point = get_close_points_in_triangle_(
      IOTA_MAP_GET(state, color_cap_green), IOTA_MAP_GET(state, color_cap_blue),
      input_color_xy);
  float cand_dist =
      get_square_dist_between_points_(input_color_xy, &cand_point);
  if (min_dist > cand_dist) {
    min_dist = cand_dist;
    min_point = cand_point;
  }

  cand_point = get_close_points_in_triangle_(
      IOTA_MAP_GET(state, color_cap_red), IOTA_MAP_GET(state, color_cap_blue),
      input_color_xy);
  cand_dist = get_square_dist_between_points_(input_color_xy, &cand_point);
  if (min_dist > cand_dist) {
    min_dist = cand_dist;
    min_point = cand_point;
  }

  return min_point;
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

  if (!is_enclosed_(state, IOTA_MAP_GET(params, color_setting))) {
    IOTA_LOG_WARN(
        "ColorXy * 100: (%i, %i) not within RGB triangle, interpolating the "
        "value.",
        (int)(100 * color_x), (int)(100 * color_y));
    GoogColorXy_ColorCoordinate valid_color_setting =
        get_interpolated_color_xy_(state, IOTA_MAP_GET(params, color_setting));

    color_x = IOTA_MAP_GET(&valid_color_setting, color_x);
    color_y = IOTA_MAP_GET(&valid_color_setting, color_y);
  }

  color_xy_set_state_(self, color_x, color_y);

  GoogColorMode* color_mode = (GoogColorMode*)user_data;
  color_mode_set_state_(color_mode, GoogColorMode_COLOR_MODE_ENUM_COLOR_XY);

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

  if (color_temp > min_color_temp || color_temp < max_color_temp) {
    IOTA_LOG_WARN("ColorTemp: %" PRId32 " out of specified bounds", color_temp);
    *error = GoogColorTemp_ERROR_VALUE_OUT_OF_RANGE;
    return kIotaTraitCallbackStatusFailure;
  }

  color_temp_set_state_(self, color_temp);
  GoogColorMode* color_mode = (GoogColorMode*)user_data;
  color_mode_set_state_(color_mode, GoogColorMode_COLOR_MODE_ENUM_COLOR_TEMP);

  return kIotaTraitCallbackStatusSuccess;
}

static QcIotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  g_light_ = GoogLightDevice_create(GoogLightDevice_WITH_ALL_COMPONENTS);

  GoogDevice* device_trait = GoogLightDevice_get_device(g_light_);
  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  GoogBrightness* dimmer = GoogLightDevice_get_dimmer(g_light_);
  GoogBrightness_set_callbacks(
      dimmer, NULL,
      (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});
  dimmer_set_state_(0.5);  // Set default brightness to 0.5.

  GoogOnOff* on_off = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_set_callbacks(
      on_off, NULL, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);

  GoogColorMode* color_mode = GoogLightDevice_get_color_mode(g_light_);
  // Setting default color mode as COLOR_XY
  color_mode_set_state_(color_mode, GoogColorMode_COLOR_MODE_ENUM_COLOR_XY);

  GoogColorXy* color_xy = GoogLightDevice_get_color_xy(g_light_);
  // Setting white as default color
  color_xy_set_state_(color_xy, 0.31, 0.32);
  GoogColorXy_set_callbacks(
      color_xy, color_mode,
      (GoogColorXy_Handlers){.set_config = &color_xy_setconfig_});

  GoogColorTemp* color_temp = GoogLightDevice_get_color_temp(g_light_);
  color_temp_set_state_(color_temp, 370);
  GoogColorTemp_set_callbacks(
      color_temp, color_mode,
      (GoogColorTemp_Handlers){.set_config = &color_temp_setconfig_});

  // A light device must have a model manifest id prefix of AI.
  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_light_, (IotaModelManifestId){"AIAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogLightDevice_destroy(g_light_);
    return NULL;
  }

  IotaOauth2Keys oauth2_keys = (IotaOauth2Keys){
      .oauth2_api_key = IOTA_OAUTH2_API_KEY,
      .oauth2_client_id = IOTA_OAUTH2_CLIENT_ID,
      .oauth2_client_secret = IOTA_OAUTH2_CLIENT_SECRET,
  };

  // TODO(awolter): OEM code should not directly assign the daemon.
  // Instead, the daemon thread should callback to the main thread
  // once it is finished initializing.
  g_qc_iota_daemon = qc_iota_daemon_create(iota_device, "light", &oauth2_keys);

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  IotaDaemon* daemon = (IotaDaemon*)g_qc_iota_daemon;
  IotaStatus status = is_iota_status_success(
      iota_daemon_read_device_state(daemon, device_state));
  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("Unable to restore device state: %i", status);
  }

  // Set defaults for read-write values.
  IOTA_MAP_SET_DEFAULT(device_state, name, "QAL");
  IOTA_MAP_SET_DEFAULT(device_state, description, "QAL 9000");

  // Set fixed hardware values.
  IOTA_MAP_SET(device_state, hardware_id, "QAL 9000 v1.0");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version,
               "Example Light v95, libiota " IOTA_VERSION_STRING);

  // Set the read-only color capabilities, establishing the triangle of
  // color values supported by this device.
  // (There could be issues in representing these float values in older sdk.)
  GoogColorXy_State* color_xy_state = GoogColorXy_get_state(color_xy);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_red), color_x, 0.64);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_red), color_y, 0.33);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_green), color_x, 0.30);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_green), color_y, 0.60);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_blue), color_x, 0.15);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_blue), color_y, 0.06);

  // Set the min and max values supported by this device.
  // Using sample min and max values.
  GoogColorTemp_State* color_temp_state = GoogColorTemp_get_state(color_temp);
  IOTA_MAP_SET(color_temp_state, min_color_temp, 500);
  IOTA_MAP_SET(color_temp_state, max_color_temp, 153);

  qc_iota_daemon_set_connected(g_qc_iota_daemon, g_is_qc_iota_dev_connected);

  return g_qc_iota_daemon;
}

/**
 * Updates the power switch state to on. This method should be
 * called from the daemon thread context.
 */
static void set_power_switch_on_(void* context) {
  set_power_switch_(GoogOnOff_ON_OFF_STATE_ON);
}

/**
 * Updates the power switch state to off. This method should be
 * called from the daemon thread context.
 */
static void set_power_switch_off_(void* context) {
  set_power_switch_(GoogOnOff_ON_OFF_STATE_OFF);
}

/**
 * CLI function to handle power switch on off toggle.
 */
static A_INT32 cli_update_power_switch_(A_INT32 argc, A_CHAR* argv[]) {
  if (argc != 2) {
    IOTA_LOG_INFO("Expected on/off state");
    return A_ERROR;
  }

  if (!stricmp(argv[1], "on")) {
    qc_iota_daemon_queue_application_job(g_qc_iota_daemon, set_power_switch_on_,
                                         NULL);
  } else if (!stricmp(argv[1], "off")) {
    qc_iota_daemon_queue_application_job(g_qc_iota_daemon,
                                         set_power_switch_off_, NULL);
  } else {
    IOTA_LOG_INFO("Invalid power switch state");
  }

  return A_OK;
}

/**
 * Entry point to iota light application. This function is
 * called from app_start.
 */
void qc_iota_app_main(void) {
  QcIotaAppConfig config = (QcIotaAppConfig){
      .cli_commands = iota_light_cli_commands,
      .num_commands =
          sizeof(iota_light_cli_commands) / sizeof(iota_light_cli_commands[0]),
      .create_daemon = create_daemon_,
  };

  qc_iota_dev_framework_init(&config);
}
