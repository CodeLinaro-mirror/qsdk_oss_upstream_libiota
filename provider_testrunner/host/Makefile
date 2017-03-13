#
# Copyright 2017 Google Inc.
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

DEPTH := ../..

include $(DEPTH)/build/common.mk
include $(DEPTH)/platform/host/common.mk
include $(DEPTH)/provider_tests/common.mk
include $(DEPTH)/examples/host/framework/common.mk

PROVIDER_TEST := provider_test
PROVIDER_OUT_DIR := $(ARCH_OUT_DIR)/$(PROVIDER_TEST)
PROVIDER_BIN := $(PROVIDER_OUT_DIR)/$(PROVIDER_TEST)
PROVIDER_SRC_DIR := $(IOTA_ROOT)/provider_testrunner/host

PROVIDER_SOURCES := $(wildcard $(PROVIDER_SRC_DIR)/*.c)
PROVIDER_OBJECTS := $(addprefix $(PROVIDER_OUT_DIR)/,$(notdir $(PROVIDER_SOURCES:.c=.o)))

$(PROVIDER_OUT_DIR):
	@mkdir -p $@

$(PROVIDER_OUT_DIR)/%.o: $(PROVIDER_SRC_DIR)/%.c | $(PROVIDER_OUT_DIR)
	$(COMPILE.cc)

$(PROVIDER_BIN): $(LIBIOTA_STATIC_LIB) $(PLATFORM_STATIC_LIB) \
        $(HOST_DEVFW_LIB) $(LIBPTEST_LIB) \
	$(PROVIDER_OBJECTS) | $(PROVIDER_OUT_DIR)
	$(CC) -Wl,--start-group $^ -Wl,--end-group -o $@ $(LDLIBS) $(PLATFORM_LDLIBS)

all: $(PROVIDER_BIN)

clean:
	rm -rf $(PROVIDER_OUT_DIR)

.DEFAULT_GOAL := all
.PHONY: all clean

-include $(PROVIDER_OBJECTS:.o=.d)
