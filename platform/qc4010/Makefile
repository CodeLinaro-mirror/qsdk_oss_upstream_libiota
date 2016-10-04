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

DEPTH := ../..

include $(DEPTH)/build/qc_common.mk

# Platform-specific objects
PLATFORM_OUT_DIR := $(ARCH_OUT_DIR)/platform/qc4010
PLATFORM_SRC_DIR := $(IOTA_ROOT)/platform/qc4010

PLATFORM_SOURCES := $(wildcard $(PLATFORM_SRC_DIR)/*.c)
PLATFORM_OBJECTS := $(addprefix $(PLATFORM_OUT_DIR)/,$(notdir $(PLATFORM_SOURCES:.c=.o)))
PLATFORM_DEPENDS := $(addprefix $(PLATFORM_OUT_DIR)/,$(notdir $(PLATFORM_SOURCES:.c=.d)))

$(PLATFORM_OUT_DIR):
	@mkdir -p $@

$(PLATFORM_OUT_DIR)/%.o : $(PLATFORM_SRC_DIR)/%.c | $(PLATFORM_OUT_DIR)
	$(COMPILE.cc)

# Third-party objects
THIRD_PARTY_OUT_DIR := $(ARCH_OUT_DIR)/third_party
THIRD_PARTY_SRC_DIR := $(IOTA_ROOT)/third_party

JSMN_OUT_DIR := $(THIRD_PARTY_OUT_DIR)/jsmn
JSMN_SRC_DIR := $(THIRD_PARTY_SRC_DIR)/jsmn

JSMN_SOURCES := $(JSMN_SRC_DIR)/jsmn.c
JSMN_OBJECTS := $(addprefix $(JSMN_OUT_DIR)/,$(notdir $(JSMN_SOURCES:.c=.o)))
JSMN_DEPENDS := $(addprefix $(JSMN_OUT_DIR)/,$(notdir $(JSMN_SOURCES:.c=.d)))

$(JSMN_OUT_DIR):
	@mkdir -p $@

$(JSMN_OUT_DIR)/%.o: $(JSMN_SRC_DIR)/%.c | $(JSMN_OUT_DIR)
	$(COMPILE.cc) -I$(JSMN_SRC_DIR)

# Platform-independent objects
LIBIOTA_OUT_DIR := $(ARCH_OUT_DIR)/libiota
LIBIOTA_SRC_DIR := $(IOTA_ROOT)/src

LIBIOTA_SOURCES := $(wildcard $(LIBIOTA_SRC_DIR)/*.c)
LIBIOTA_OBJECTS := $(addprefix $(LIBIOTA_OUT_DIR)/,$(notdir $(LIBIOTA_SOURCES:.c=.o)))
LIBIOTA_DEPENDS := $(addprefix $(LIBIOTA_OUT_DIR)/,$(notdir $(LIBIOTA_SOURCES:.c=.d)))

$(LIBIOTA_OUT_DIR):
	@mkdir -p $@

$(LIBIOTA_OUT_DIR)/%.o : $(LIBIOTA_SRC_DIR)/%.c | $(LIBIOTA_OUT_DIR)
	$(COMPILE.cc)

# Libiota library build
$(LIBIOTA_LIB): $(PLATFORM_OBJECTS) \
	$(LIBIOTA_OBJECTS) \
	$(LIBIOTA_SCHEMA_OBJECTS) \
	$(LIBIOTA_SCHEMA_TRAITS_OBJECTS) \
	$(LIBIOTA_SCHEMA_INTERFACES_OBJECTS) \
	$(CLOUD_COMMON_OBJECTS) \
	$(PROVIDER_COMMON_OBJECTS) \
	$(JSMN_OBJECTS) \
	| $(LIBDIR)
	$(LINK.a)

all: $(PLATFORM_OBJECTS) $(LIBIOTA_OBJECTS) $(LIBIOTA_SCHEMA_OBJECTS) \
	$(LIBIOTA_SCHEMA_TRAITS_OBJECTS) $(LIBIOTA_SCHEMA_INTERFACES_OBJECTS) \
	$(CLOUD_COMMON_OBJECTS) $(PROVIDER_COMMON_OBJECTS) $(JSMN_OBJECTS) \
	$(LIBIOTA_LIB)

clean:
	$(RMDIR) $(ARCH_OUT_DIR)
	$(RM) $(LIBIOTA_LIB)

mkdbg:
	@echo pwd=`pwd`
	@echo PLATFORM_SRC_DIR = $(PLATFORM_SRC_DIR)
	@echo PLATFORM_OUT_DIR = $(PLATFORM_OUT_DIR)
	@echo PLATFORM_SOURCES = $(PLATFORM_SOURCES)
	@echo LIBIOTA_SRC_DIR = $(LIBIOTA_SRC_DIR)
	@echo LIBIOTA_OUT_DIR = $(LIBIOTA_OUT_DIR)
	@echo LIBIOTA_SOURCES = $(LIBIOTA_SOURCES)
	@echo JSMN_SRC_DIR = $(JSMN_SRC_DIR)
	@echo JSMN_OUT_DIR = $(JSMN_OUT_DIR)
	@echo JSMN_SOURCES = $(JSMN_SOURCES)
	@echo COMPILE.cc = $(COMPILE.cc)
	@echo LINK.a = $(LINK.a)

.PHONY: all clean mkdbg

-include $(PLATFORM_DEPENDS)
-include $(JSMN_DEPENDS)
-include $(LIBIOTA_DEPENDS)
