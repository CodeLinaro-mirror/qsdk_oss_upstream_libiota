#
# Copyright 2016 Google Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

PLATFORM_OUT_DIR := $(ARCH_OUT_DIR)/platform/host
PLATFORM_SRC_DIR := $(IOTA_ROOT)/platform/host

PLATFORM_SOURCES := $(wildcard $(PLATFORM_SRC_DIR)/*.c)
PLATFORM_OBJECTS := $(addprefix $(PLATFORM_OUT_DIR)/,$(notdir $(PLATFORM_SOURCES:.c=.o)))

COMMON_FLAGS += -DSUPPORTS_FLOATING_POINT_FORMAT

PLATFORM_LIBS += -lcurl

$(PLATFORM_OUT_DIR):
	@mkdir -p $@

$(PLATFORM_OUT_DIR)/%.o: $(PLATFORM_SRC_DIR)/%.c | $(PLATFORM_OUT_DIR)
	$(COMPILE.cc)

-include $(PLATFORM_OBJECTS:.o=.d)
