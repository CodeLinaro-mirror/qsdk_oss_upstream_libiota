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

#include <time.h>

/*
 * This file provides wrappers for qc time functions. The wrapper are
 * created because qc sdk redefines time_t and hence qc sdk methods
 * cannot be called directly from provider implementation which includes
 * standard time.h
 */

/*
 * This function gets the current time in seconds from the unix epoch. sntp
 * client mode should be enabled before calling this function to ensure
 * correct unix epoch time is retrieved.
 */
time_t qc_iota_get_sntp_time_of_day();
