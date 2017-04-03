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

#ifndef LIBIOTA_PROVIDER_TESTS_IOTA_UNITY_H_
#define LIBIOTA_PROVIDER_TESTS_IOTA_UNITY_H_

#ifdef __cplusplus
extern "C" {
#endif

void iota_putchar(int);
void iota_flush(void);

#define RUN_TEST(TestFunc, arg)               \
  {                                           \
    Unity.CurrentTestName = #TestFunc;        \
    Unity.CurrentTestLineNumber = 0;          \
    Unity.NumberOfTests++;                    \
    if (TEST_PROTECT()) {                     \
      TestFunc(arg);                          \
    }                                         \
    if (TEST_PROTECT() && !TEST_IS_IGNORED) { \
      tearDown_(arg);                         \
    }                                         \
    UnityConcludeTest();                      \
  }

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_PROVIDER_TESTS_IOTA_UNITY_H_
