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

#ifndef LIBIOTA_INCLUDE_IOTA_MACRO_H_
#define LIBIOTA_INCLUDE_IOTA_MACRO_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Multi line MACRO definition helpers.
 */
#define IOTA_MACRO_BEGIN do {
#define IOTA_MACRO_END \
  }                    \
  while (0)

/**
 * Convert integer macros to string.
 */
#define IOTA_STRINGIFY1(s) #s
#define IOTA_STRINGIFY(s) IOTA_STRINGIFY1(s)

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_MACRO_H_
