// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "qcom_system.h"
#include "base.h"
#include "targaddrs.h"

#include "examples/qc4010/common/dev_framework.h"

// Entry point to application.
void app_start(void) {
  QCOM_SYS_START_PARA_t sysStartPara;

  sysStartPara.isMccEnabled = 0;
  sysStartPara.numOfVdev = 1;

#if defined(FPGA)
#if defined(ENABLED_MCC_MODE)
  sysStartPara.isMccEnabled = ENABLED_MCC_MODE;
#endif

#if defined(NUM_OF_VDEVS)
  sysStartPara.numOfVdev = NUM_OF_VDEVS;
#endif
#else
  /*
  * For asic version, the MCC and device number are set in sdk_proxy.
  */
  if (HOST_INTEREST->hi_option_flag2 & HI_OPTION_MCC_ENABLE) {
    sysStartPara.isMccEnabled = 1;
  }
#if defined(NUM_OF_VDEVS)
  sysStartPara.numOfVdev = NUM_OF_VDEVS;
#else
  sysStartPara.numOfVdev =
      ((HOST_INTEREST->hi_option_flag >> HI_OPTION_NUM_DEV_SHIFT) &
       HI_OPTION_NUM_DEV_MASK);
#endif
#endif

  qcom_sys_start(qc_iota_dev_framework_init, &sysStartPara);

  return;
}
