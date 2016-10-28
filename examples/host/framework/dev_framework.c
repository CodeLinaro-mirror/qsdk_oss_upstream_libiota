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

#include "examples/host/framework/dev_framework.h"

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
#include "platform/host/daemon.h"

extern IotaDaemon* g_iota_daemon;

static void registration_complete_(IotaStatus status, void* context) {
  if (!is_iota_status_success(status)) {
    IOTA_LOG_INFO("Registration Failed, Status=%d.", status);
  } else {
    IOTA_LOG_INFO("Registration Succeeded.");
  }
  free(context);
}

/**
 * Signals the handler to gracefully shut down the daemon.
 */
void signal_handler(int sig) {
  // Reset the handler so that future attempts kill the program.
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

  char network_iface[IFNAMSIZ];
  strncpy(network_iface, (char*)args, IFNAMSIZ);
  free(args);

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
              host_iota_daemon_set_connected(g_iota_daemon, true);
              stored_state = true;
              break;
            case RTM_DELADDR:
              IOTA_LOG_INFO("Network interface is now disconnected.");
              host_iota_daemon_set_connected(g_iota_daemon, false);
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
      host_iota_daemon_set_connected(g_iota_daemon, current_state);
      stored_state = current_state;
    }
  }
}

void host_iota_dev_framework_init(HostIotaFrameworkConfig* framework_config) {
  char* registration_ticket = NULL;
  char* network_iface = NULL;
  pthread_t connectivity_thread;

  // Register signal handler to catch interrupt.
  register_signal_handler();

  IotaFrameworkConfig* config = (IotaFrameworkConfig*)framework_config;

  int opt;
  while ((opt = getopt(framework_config->argc, framework_config->argv,
                       "r:i:")) != -1) {
    switch (opt) {
      case 'r': {
        registration_ticket = strdup(optarg);
        break;
      }
      case 'i': {
        network_iface = strdup(optarg);
      }
    }
  }

  host_iota_daemon_create_and_run((void*)config->builder);

  // TODO(prashanthsw): Setting network interface will make the daemon connect
  // and disconnect when the interface goes down, but does not guarantee that
  // the underlying http provider uses the interface. i.e. you can be connected
  // through eth0, but watching the network state of wlan0. We should require
  // that requests are sent only through the specified interface.
  if (network_iface) {
    // Set connected state by checking initial connectivity state.
    host_iota_daemon_set_connected(g_iota_daemon,
                                   connectivity_check_(network_iface));

    // Start thread to observe connectivity events.
    pthread_create(&connectivity_thread, NULL,
                   (void*)&connectivity_event_register_, (void*)network_iface);
    pthread_detach(connectivity_thread);
  } else {
    host_iota_daemon_set_connected(g_iota_daemon, true);
  }

  if (registration_ticket != NULL) {
    host_iota_daemon_register(g_iota_daemon, registration_ticket,
                              registration_complete_, registration_ticket);
  }
}
