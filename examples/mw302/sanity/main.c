// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <wmstdio.h>
#include <wm_os.h>
#include <wmlog.h>
#include <cli.h>
#include <wmtime.h>
#include <wmerrno.h>

extern bool time_test(void);

static const char* logger = "libiota_test";

#define MW_IOTA_TEST(test_name)            \
  if (test_name()) {                       \
    wmlog(logger, #test_name " passed");   \
  } else {                                 \
    wmlog_e(logger, #test_name " failed"); \
  }

int init_(void) {
  // Cli init is required to get the command prompt on serial terminal.
  int rv = cli_init();
  if (rv != WM_SUCCESS) {
    wmlog_e(logger, "Cli init failed.");
    return rv;
  }

  // For time apis.
  rv = wmtime_init();
  if (rv != WM_SUCCESS) {
    wmlog_e(logger, "wmtime_init failed");
    return rv;
  }

  // For adding debug time apis like set time on serial command prompt.
  rv = wmtime_cli_init();
  if (rv != WM_SUCCESS) {
    wmlog_e(logger, "wmtime cli init failed");
    return rv;
  }

  return WM_SUCCESS;
}

int main(void) {
  wmstdio_init(UART0_ID, 0);
  wmlog(logger, "Application started");

  if (init_() != WM_SUCCESS) {
    wmlog_e(logger, "Error initializing WM SDK");
    return -1;
  }

  MW_IOTA_TEST(time_test);

  while (1) {
    /* Sleep  15 seconds */
    os_thread_sleep(os_msec_to_ticks(15000));
  }
  return 0;
}
