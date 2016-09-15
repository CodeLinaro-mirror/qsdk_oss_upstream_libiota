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

DEPTH := ../../..

include $(DEPTH)/build/common.mk
include $(IOTA_ROOT)/platform/host/common.mk

TEST := host_Dummy

TEST_OUT_DIR := $(ARCH_OUT_DIR)/integration_tests/
TEST_SRC_DIR := $(IOTA_ROOT)/integration_tests/host/$(TEST)

TEST_BIN := $(TEST_OUT_DIR)/$(TEST)

all: $(TEST_BIN)
integration_binaries: $(TEST_BIN)

TEST_SOURCES := $(wildcard $(TEST_SRC_DIR)/*.c)
TEST_OBJECTS := $(addprefix $(TEST_OUT_DIR)/,$(notdir $(TEST_SOURCES:.c=.o)))

$(TEST_OUT_DIR):
	@mkdir -p $@

$(TEST_OUT_DIR)/%.o: $(TEST_SRC_DIR)/%.c | $(TEST_OUT_DIR)
	$(COMPILE.cc) -DIOTA_LOG_LEVEL=IOTA_LOG_LEVEL_DEBUG

$(TEST_BIN): LDLIBS += $(PLATFORM_LIBS)
$(TEST_BIN): $(TEST_OBJECTS) $(PLATFORM_OBJECTS) $(LIBIOTA_STATIC_LIB)
	$(LINK.cc)

integration_tests: autotest integration_binaries
	$(AUTOTEST_OUT_DIR)/site_utils/test_iota.py host_Dummy

.DEFAULT_GOAL := all
.PHONY: all clean integration_tests

-include $(TEST_OBJECTS:.o=.d)
