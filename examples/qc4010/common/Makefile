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

default: all

DEPTH := ../../..

include $(DEPTH)/build/qc_common.mk
include $(DEPTH)/examples/qc4010/common.mk

DEVFW_OUT_DIR := $(ARCH_OUT_DIR)/examples/common
DEVFW_SRC_DIR := $(IOTA_ROOT)/examples/qc4010/common

DEVFW_SOURCES := $(wildcard $(DEVFW_SRC_DIR)/*.c)
DEVFW_OBJECTS := $(addprefix $(DEVFW_OUT_DIR)/,$(notdir $(DEVFW_SOURCES:.c=.o)))
DEVFW_DEPENDS := $(addprefix $(DEVFW_OUT_DIR)/,$(notdir $(DEVFW_SOURCES:.c=.d)))

$(DEVFW_OUT_DIR):
	@mkdir -p $@

$(DEVFW_OUT_DIR)/%.o : $(DEVFW_SRC_DIR)/%.c | $(DEVFW_OUT_DIR)
	$(COMPILE.cc)

$(IOTA_DEVFW_LIB): $(DEVFW_OBJECTS)
	$(LINK.a)

all: $(DEVFW_OBJECTS) $(IOTA_DEVFW_LIB)

clean:
	$(RMDIR) $(DEVFW_OUT_DIR)
	$(RM) $(IOTA_DEVFW_LIB)

mkdbg:
	@echo pwd=`pwd`
	@echo DEVFW_SRC_DIR = $(DEVFW_SRC_DIR)
	@echo DEVFW_OUT_DIR = $(DEVFW_OUT_DIR)
	@echo DEVFW_SOURCES = $(DEVFW_SOURCES)
	@echo COMPILE.cc = $(COMPILE.cc)
	@echo LINK.a = $(LINK.a)

.PHONY: all clean mkdbg

-include $(DEVFW_DEPENDS)
