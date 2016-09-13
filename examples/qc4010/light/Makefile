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

LIGHT_OUT = $(IMAGEDIR)/iota_light.out
LIGHT_LIB = $(LIBDIR)/libiota_light.a

LIGHT_OUT_DIR := $(ARCH_OUT_DIR)/examples/light
LIGHT_SRC_DIR := $(IOTA_ROOT)/examples/qc4010/light

LIGHT_SOURCES := $(wildcard $(LIGHT_SRC_DIR)/*.c)
LIGHT_OBJECTS := $(addprefix $(LIGHT_OUT_DIR)/,$(notdir $(LIGHT_SOURCES:.c=.o)))
LIGHT_DEPENDS := $(addprefix $(LIGHT_OUT_DIR)/,$(notdir $(LIGHT_SOURCES:.c=.d)))

$(LIGHT_OUT_DIR):
	@mkdir -p $@

$(LIGHT_OUT_DIR)/%.o : $(LIGHT_SRC_DIR)/%.c | $(LIGHT_OUT_DIR)
	$(COMPILE.cc)

$(LIGHT_LIB): $(LIGHT_OBJECTS) | $(LIBDIR)
	$(LINK.a)

$(LIGHT_OUT): $(LIGHT_LIB) iotalibs | $(IMAGEDIR)
	$(CC) -Wl,--start-group $(LIGHT_LIB) $(COMMON_LIBS) -Wl,--end-group -o $@ $(LDFLAGS)

all: $(LIGHT_OBJECTS) $(LIGHT_LIB) $(LIGHT_OUT)

clean: iotalibs
	$(RMDIR) $(LIGHT_OUT_DIR)
	$(RM) $(LIGHT_LIB)
	$(RM) $(LIGHT_OUT)

.PHONY: all clean mkdbg

mkdbg:
	@echo pwd=`pwd`
	@echo LIGHT_OUT = $(LIGHT_OUT)
	@echo LIGHT_LIB = $(LIGHT_LIB)
	@echo LIGHT_SRC_DIR = $(LIGHT_SRC_DIR)
	@echo LIGHT_OUT_DIR = $(LIGHT_OUT_DIR)
	@echo LIGHT_SOURCES = $(LIGHT_SOURCES)
	@echo COMPILE.cc = $(COMPILE.cc)
	@echo LINK.a = $(LINK.a)
	@echo LDFLAGS = $(LDFLAGS)

-include $(LIGHT_DEPENDS)
