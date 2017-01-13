/*
 * Copyright 2017 Google Inc.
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

#include "examples/common/devices/television.h"
#include "examples/qc4010/framework/dev_framework.h"

#include "iota/log.h"

IotaDaemon* g_iota_daemon = NULL;
GoogTelevisionDevice* g_television = NULL;

static IotaDaemon* create_television_daemon_(void) {
  g_television =
      GoogTelevisionDevice_create(GoogTelevisionDevice_WITH_ALL_COMPONENTS);

  IotaDevice* iota_device = iota_device_create_from_interface(
      (IotaInterface*)g_television, (IotaModelManifestId){"ARAAA"});
  if (!iota_device) {
    IOTA_LOG_ERROR("Device create from interface failed");
    GoogTelevisionDevice_destroy(g_television);
    return NULL;
  }

  g_iota_daemon = qc_fraemwork_create_daemon("television", iota_device);
  example_television_configure(g_television, g_iota_daemon,
                               "QC4010 Television");

  return g_iota_daemon;
}

/**
 * Entry point to iota television controller application. This function is
 * called from app_start.
 */
void qc_iota_app_main(void) {
  QcIotaFrameworkConfig config = (QcIotaFrameworkConfig){
      .base =
          (IotaFrameworkConfig){
              .cli_commands = NULL,
              .num_commands = 0,
              .builder = create_television_daemon_,
          },
      .user_data = NULL,
  };

  qc_framework_main(&config);
}
