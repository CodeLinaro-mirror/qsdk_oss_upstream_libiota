// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// TODO(borthakur): This is a place holder for iota light implementaiton.
// For now it just includes/instantiates some functions to test build
// link sanity

#include "src/log.h"
#include "iota/buffer.h"

#include <wmstdio.h>
#include <wm_os.h>

int main(void) {
  int count = 0;

  wmstdio_init(UART0_ID, 0);

  wmprintf("Iota Light: application started\r\n");

  uint8_t bytes[10];
  IotaBuffer buf = iota_buffer(bytes, 0, 10);

  IOTA_LOG_INFO("LOG INFO Starting light example.\n");

  while (1) {
    count++;
    wmprintf("Iota Light: iteration %d\r\n", count);

    /* Sleep  5 seconds */
    os_thread_sleep(os_msec_to_ticks(5000));
  }
  return 0;
}
