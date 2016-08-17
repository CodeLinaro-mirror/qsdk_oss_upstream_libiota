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

SANITY_OUT = $(IMAGEDIR)/iota_sanity.out
SANITY_LIB = $(LIBDIR)/libiota_sanity.a

SANITY_OUT_DIR := $(ARCH_OUT_DIR)/examples/sanity
SANITY_SRC_DIR := $(IOTA_ROOT)/examples/qc4010/sanity

SANITY_SOURCES := $(wildcard $(SANITY_SRC_DIR)/*.c)
SANITY_OBJECTS := $(addprefix $(SANITY_OUT_DIR)/,$(notdir $(SANITY_SOURCES:.c=.o)))
SANITY_DEPENDS := $(addprefix $(SANITY_OUT_DIR)/,$(notdir $(SANITY_SOURCES:.c=.d)))

$(SANITY_OUT_DIR):
	@mkdir -p $@

$(SANITY_OUT_DIR)/%.o : $(SANITY_SRC_DIR)/%.c | $(SANITY_OUT_DIR)
	$(COMPILE.cc)

$(SANITY_LIB): $(SANITY_OBJECTS) | $(SANITY_OUT_DIR)
	$(LINK.a)

$(SANITY_OUT): iotalibs $(COMMON_LIBS) | $(SANITY_LIB) $(IMAGEDIR)
	$(CC) $(LDFLAGS) -Wl,--start-group $(SANITY_LIB) $(COMMON_LIBS) -Wl,--end-group -o $@

all: iotalibs $(SANITY_OBJECTS) $(SANITY_LIB) $(SANITY_OUT)

clean:
	$(RMDIR) $(SANITY_OUT_DIR)
	$(RM) $(SANITY_LIB)
	$(RM) $(SANITY_OUT)

mkdbg:
	@echo pwd=`pwd`
	@echo SANITY_OUT = $(SANITY_OUT)
	@echo SANITY_LIB = $(SANITY_LIB)
	@echo SANITY_SRC_DIR = $(SANITY_SRC_DIR)
	@echo SANITY_OUT_DIR = $(SANITY_OUT_DIR)
	@echo SANITY_SOURCES = $(SANITY_SOURCES)
	@echo COMPILE.cc = $(COMPILE.cc)
	@echo LINK.a = $(LINK.a)
	@echo LDFLAGS = $(LDFLAGS)

.PHONY: all clean mkdbg

-include $(SANITY_DEPENDS)
