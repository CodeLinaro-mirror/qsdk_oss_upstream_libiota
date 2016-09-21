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
include $(DEPTH)/platform/host/common.mk

EXAMPLE := light

EXAMPLE_OUT_DIR := $(ARCH_OUT_DIR)/examples/$(EXAMPLE)
EXAMPLE_SRC_DIR := $(IOTA_ROOT)/examples/host/$(EXAMPLE)

EXAMPLE_BIN := $(EXAMPLE_OUT_DIR)/$(EXAMPLE)

all: $(EXAMPLE_BIN)

EXAMPLE_SOURCES := $(wildcard $(EXAMPLE_SRC_DIR)/*.c)
EXAMPLE_OBJECTS := $(addprefix $(EXAMPLE_OUT_DIR)/,$(notdir $(EXAMPLE_SOURCES:.c=.o)))

$(EXAMPLE_OUT_DIR):
	@mkdir -p $@

$(EXAMPLE_OUT_DIR)/%.o: $(EXAMPLE_SRC_DIR)/%.c | $(EXAMPLE_OUT_DIR)
	$(COMPILE.cc)

$(EXAMPLE_BIN): LDLIBS += $(PLATFORM_LIBS)
$(EXAMPLE_BIN): $(EXAMPLE_OBJECTS) $(PLATFORM_OBJECTS) $(LIBIOTA_STATIC_LIB)
	$(LINK.cc)

.DEFAULT_GOAL := all
.PHONY: all clean

-include $(EXAMPLE_OBJECTS:.o=.d)

ifdef IOTA_OAUTH2_KEYS_HEADER
CPPFLAGS += -DIOTA_OAUTH2_KEYS_HEADER='"$(IOTA_OAUTH2_KEYS_HEADER)"'
endif
