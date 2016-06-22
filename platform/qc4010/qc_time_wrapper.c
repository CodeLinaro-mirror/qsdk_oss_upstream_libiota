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

#include "platform/qc4010/qc_time_wrapper.h"

#include "qcom_sntp.h"

extern A_UINT8 g_iota_network_interface_id;

time_t qc_iota_get_sntp_time_of_day() {
  tSntpTM now;
  qcom_sntp_get_time_of_day(g_iota_network_interface_id, &now);
  return now.tv_sec;
}
