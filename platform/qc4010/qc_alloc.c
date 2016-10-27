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

#include <qcom/qcom_mem.h>
#include <stdlib.h>
#include <string.h>

void* iota_mem_realloc(void* ptr, unsigned int size) {
  void* new_ptr = qcom_mem_alloc(size);
  if (!new_ptr) {
    return NULL;
  }
  if (ptr) {
    memcpy(new_ptr, ptr, size);
    qcom_mem_free(ptr);
  }
  return new_ptr;
}
