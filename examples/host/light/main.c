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

#include <netdb.h>
#include <net/if.h>
#include <netinet/in.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>

#include <ifaddrs.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#include "iota/log.h"
#include "iota/oauth_keys.h"
#include "iota/schema/traits/goog_color_xy.h"
#include "iota/schema/traits/goog_device.h"
#include "iota/schema/interfaces/goog_light_device.h"
#include "iota/version.h"
#include "platform/host/daemon.h"


static IotaDaemon* g_iota_daemon_;
static GoogLightDevice* g_light_;
static char* g_cacert_file_;

/**
 * Signals the handler to gracefully shut down the daemon.
 */
void signal_handler(int sig) {
  // Reset the handler to default for this signal so that future attempts
  // kill the program.
  struct sigaction action;
  action.sa_handler = SIG_DFL;
  if (sigemptyset(&action.sa_mask) != 0) {
    perror("sigemptyset failed: ");
    exit(1);
  }
  action.sa_flags = 0;
  if (sigaction(sig, &action, NULL) != 0) {
    perror("sigaction failed in handler: ");
    exit(1);
  }
}

void register_signal_handler() {
  struct sigaction action;
  action.sa_handler = signal_handler;
  if (sigemptyset(&action.sa_mask) != 0) {
    perror("sigemptyset failed: ");
    exit(1);
  }
  action.sa_flags = 0;

  if (sigaction(SIGINT, &action, NULL) != 0) {
    perror("Setting signal failed\n");
    exit(1);
  }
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

  IotaStatus status =
      iota_daemon_write_device_state(g_iota_daemon_, device_state);
  if (!is_iota_status_success(status)) {
    printf("Error saving device state: %d\n", status);
  }

  return kIotaTraitCallbackStatusSuccess;
}

static void onoff_set_state_(GoogOnOff* on_off,
                             GoogOnOff_OnOffState on_off_state) {
  IOTA_LOG_INFO("turning light %s",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? "on" : "off"));
  IOTA_LOG_INFO(" _");
  IOTA_LOG_INFO("(%c)",
                (on_off_state == GoogOnOff_ON_OFF_STATE_ON ? '1' : '0'));
  IOTA_LOG_INFO(" =");

  IOTA_MAP_SET(GoogOnOff_get_state(on_off), state, on_off_state);
}

static void dimmer_set_state_(GoogBrightness* brightness,
                              float brightness_state) {
  static const int kSteps = 10;
  char histogram[kSteps + 1];

  int max_step = brightness_state * (kSteps + 1);
  if (max_step > kSteps) {
    max_step = kSteps;
  }
  for (int i = 0; i < kSteps; ++i) {
    histogram[i] = (i < max_step ? '*' : ' ');
  }
  histogram[kSteps] = '\0';
  IOTA_LOG_INFO("Bright: |%s|", histogram);

  IOTA_MAP_SET(GoogBrightness_get_state(brightness), brightness,
               brightness_state);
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

  onoff_set_state_(self, IOTA_MAP_GET(params, state));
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

  dimmer_set_state_(self, target_brightness);

  GoogOnOff* on_off = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_OnOffState on_off_state =
      IOTA_MAP_GET(GoogOnOff_get_state(on_off), state);

  if (target_brightness == 0 && on_off_state == GoogOnOff_ON_OFF_STATE_ON) {
    IOTA_LOG_INFO("Brightness is zero, turning light off.");
    onoff_set_state_(on_off, GoogOnOff_ON_OFF_STATE_OFF);

  } else if (target_brightness != 0 &&
             on_off_state == GoogOnOff_ON_OFF_STATE_OFF) {
    IOTA_LOG_INFO("Brightness is non-zero, turning light on.");
    onoff_set_state_(on_off, GoogOnOff_ON_OFF_STATE_ON);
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

  GoogColorXy_ColorCoordinate* color_setting =
      IOTA_MAP_GET(params, color_setting);
  color_xy_set_state_(self, IOTA_MAP_GET(color_setting, color_x),
                      IOTA_MAP_GET(color_setting, color_y));

  return kIotaTraitCallbackStatusSuccess;
}

static IotaDaemon* create_daemon_(void) {
  IOTA_LOG_INFO("Inside create_daemon_");

  g_light_ = GoogLightDevice_create(GoogLightDevice_WITH_DIMMER |
                                    GoogLightDevice_WITH_COLOR_XY);

  GoogDevice* device_trait = GoogLightDevice_get_device(g_light_);
  GoogDevice_set_callbacks(
      device_trait, NULL,
      (GoogDevice_Handlers){.set_config = &device_setconfig_});

  // Set Device trait default values.
  GoogDevice_State* device_state = GoogDevice_get_state(device_trait);

  GoogOnOff* onoff = GoogLightDevice_get_power_switch(g_light_);
  GoogOnOff_set_callbacks(
      onoff, NULL, (GoogOnOff_Handlers){.set_config = &onoff_setconfig_});
  onoff_set_state_(onoff, GoogOnOff_ON_OFF_STATE_OFF);

  GoogBrightness* dimmer = GoogLightDevice_get_dimmer(g_light_);
  dimmer_set_state_(dimmer, 0);
  GoogBrightness_set_callbacks(
      dimmer, NULL,
      (GoogBrightness_Handlers){.set_config = &dimmer_setconfig_});

  GoogColorXy* color_xy = GoogLightDevice_get_color_xy(g_light_);
  color_xy_set_state_(color_xy, 1.0, 1.0);
  GoogColorXy_set_callbacks(
      color_xy, NULL,
      (GoogColorXy_Handlers){.set_config = &color_xy_setconfig_});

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
  g_iota_daemon_ = host_iota_daemon_create(
      iota_device, "light",
      (HostIotaDaemonOptions){.oauth2_keys = &oauth2_keys,
                              .cacert_file = g_cacert_file_});

  // In a fully integrated application, the user can read the device state from
  // other storage sources.
  IotaStatus status =
      iota_daemon_read_device_state(g_iota_daemon_, device_state);
  if (!is_iota_status_success(status)) {
    IOTA_LOG_WARN("Unable to restore device state: %i", status);
  }

  // Set defaults for read-write values.
  IOTA_MAP_SET_DEFAULT(device_state, name, "HAL");
  IOTA_MAP_SET_DEFAULT(device_state, description, "HAL 9000");

  // Set fixed hardware values.
  IOTA_MAP_SET(device_state, hardware_id, "HAL 9000 v1.0");
  IOTA_MAP_SET(device_state, serial_number, "1");
  IOTA_MAP_SET(device_state, firmware_version,
               "Example Light v95, libiota " IOTA_VERSION_STRING);

  // Set the read-only color capabilities, establishing the triangle of
  // color values supported by this device.
  // TODO(rginda): Select better values.
  GoogColorXy_State* color_xy_state = GoogColorXy_get_state(color_xy);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_red), color_x, 1.0);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_red), color_y, 1.0);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_green), color_x, 1.0);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_green), color_y, 1.0);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_blue), color_x, 1.0);
  IOTA_MAP_SET(IOTA_MAP_GET(color_xy_state, color_cap_blue), color_y, 1.0);

  return g_iota_daemon_;
}

static void registration_complete_(IotaStatus status, void* context) {
  if (!is_iota_status_success(status)) {
    IOTA_LOG_INFO("Registration Failed, Status=%d.", status);
  } else {
    IOTA_LOG_INFO("Registration Succeeded.");
  }
}

static bool connectivity_check_(char* network_iface) {
  struct ifaddrs *ifaddr, *ifa;
  char ifname[IFNAMSIZ];

  if (getifaddrs(&ifaddr) == -1) {
    IOTA_LOG_ERROR("Unable to check for connectivity, assuming disconnected.");
    return false;
  }

  size_t iface_len = strlen(network_iface);
  struct ifaddrs* head = ifaddr;
  for (ifa = head; ifa != NULL; ifa = ifa->ifa_next) {
    if (strncmp(ifa->ifa_name, network_iface, iface_len) == 0) {
      if (ifa->ifa_addr &&
          getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), ifname,
                      IFNAMSIZ, NULL, 0, NI_NUMERICHOST) == 0) {
        return true;
      }
    }
  }
  freeifaddrs(ifaddr);
  return false;
}

// Check the connectivity state in a separate thread by watching for netlink
// events from the kernel. It should be noted that netlink is a 'best-effort'
// protocol and cannot be relied on to always send messages. If netlink is
// silent for too long, we check the state manually.
static void connectivity_event_register_(void* args) {
  struct sockaddr_nl nl_addr;
  struct nlmsghdr* nlhdr;
  char buffer[4096];
  int rv, msglen;

  char* network_iface = (char*)args;

  if ((rv = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE)) == -1) {
    IOTA_LOG_ERROR("Unable to create socket for netlink events");
    return;
  }

  memset(&nl_addr, 0, sizeof(nl_addr));
  nl_addr.nl_family = AF_NETLINK;
  nl_addr.nl_groups = RTMGRP_IPV4_IFADDR;

  if (bind(rv, (struct sockaddr*)&nl_addr, sizeof(nl_addr)) == -1) {
    IOTA_LOG_ERROR("Unable to bind socket for netlink events");
    return;
  }

  struct timeval tv = {.tv_sec = 60, .tv_usec = 0};
  if (setsockopt(rv, SOL_SOCKET, SO_RCVTIMEO, (char*)&tv,
                 sizeof(struct timeval)) == -1) {
    IOTA_LOG_ERROR("Unable to bind socket for netlink events");
    return;
  }

  bool stored_state = connectivity_check_(network_iface);
  int iface_len = strlen(network_iface);
  nlhdr = (struct nlmsghdr*)buffer;
  while (true) {
    while ((msglen = recv(rv, nlhdr, 4096, 0)) > 0) {
      while (NLMSG_OK(nlhdr, msglen) && nlhdr->nlmsg_type != NLMSG_DONE) {
        struct ifinfomsg* ifi = NLMSG_DATA(nlhdr);

        bool event_arrived = false;
        char ifname[IFNAMSIZ];
        if_indextoname(ifi->ifi_index, ifname);
        if (strncmp(ifname, network_iface, iface_len) == 0) {
          event_arrived = true;
          switch (nlhdr->nlmsg_type) {
            case RTM_NEWADDR:
              IOTA_LOG_INFO("Network interface is now connected.");
              host_iota_daemon_set_connected(g_iota_daemon_, true);
              stored_state = true;
              break;
            case RTM_DELADDR:
              IOTA_LOG_INFO("Network interface is now disconnected.");
              host_iota_daemon_set_connected(g_iota_daemon_, false);
              stored_state = false;
              break;
            default:
              break;
          }
        }
        if (event_arrived) {
          // Only capture first event, netlink may flood with network events.
          break;
        }
        nlhdr = NLMSG_NEXT(nlhdr, msglen);
      }
    }
    // Socket timed out, check connectivity state:
    bool current_state = connectivity_check_(network_iface);
    if (stored_state != current_state) {
      IOTA_LOG_INFO("State changed, notifying daemon.");
      host_iota_daemon_set_connected(g_iota_daemon_, current_state);
      stored_state = current_state;
    }
  }
}

int main(int argc, char** argv) {
  IOTA_LOG_INFO("Starting light example.");

  char* registration_ticket = NULL;
  char* network_iface = NULL;
  pthread_t connectivity_thread;
  g_cacert_file_ = NULL;

  int opt;
  while ((opt = getopt(argc, argv, "r:c:i:")) != -1) {
    switch (opt) {
      case 'r': {
        registration_ticket = strdup(optarg);
        break;
      }
      case 'c': {
        g_cacert_file_ = strdup(optarg);
        break;
      }
      case 'i': {
        network_iface = strdup(optarg);
      }
    }
  }

  // Register signal handler to catch interrupt.
  register_signal_handler();

  // Create the daemon and run it.
  host_iota_daemon_create_and_run((void*)create_daemon_);

  // TODO(prashanthsw): Setting network interface will make the daemon connect
  // and disconnect when the interface goes down, but does not guarantee that
  // the underlying http provider uses the interface. i.e. you can be connected
  // through eth0, but watching the network state of wlan0. We should require
  // that requests are sent only through the specified interface.
  if (network_iface) {
    // Set connected state by checking initial connectivity state.
    host_iota_daemon_set_connected(g_iota_daemon_,
                                   connectivity_check_(network_iface));

    // Start thread to observe connectivity events.
    pthread_create(&connectivity_thread, NULL,
                   (void*)&connectivity_event_register_, (void*)network_iface);
    pthread_detach(connectivity_thread);
  } else {
    // If no interface is specified, force state to connected.
    host_iota_daemon_set_connected(g_iota_daemon_, true);
  }

  // Register the device.
  if (registration_ticket != NULL) {
    host_iota_daemon_register(g_iota_daemon_, registration_ticket,
                              registration_complete_, NULL);
  }

  // Wait until a handled signal arrives.
  pause();

  host_iota_daemon_stop_and_destroy(g_iota_daemon_);

  if (registration_ticket != NULL) {
    free(registration_ticket);
  }
  if (g_cacert_file_ != NULL) {
    free(g_cacert_file_);
  }
  if (network_iface != NULL) {
    free(network_iface);
  }

  return 0;
}
