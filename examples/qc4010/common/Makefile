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

LIBIOTA_ROOT_DIR := ../../..
LIBIOTA_QC_DIR := examples/qc4010/common

include $(LIBIOTA_ROOT_DIR)/platform/qc4010/qc_common.mk

LIBIOTA_OUT_DIR := $(LIBIOTA_ROOT_DIR)/$(IOTA_OUT)
PLATFORM_OUT_DIR := $(LIBIOTA_OUT_DIR)/$(LIBIOTA_QC_DIR)

IOTA_DEVFW_LIB = $(LIBDIR)/iotadevfw.a

CFLAGS = $(IOTA_COPTS) $(IOTA_DEFINES) $(IOTA_INCLUDES)

CC = xt-xcc
AR = xt-ar
RM = rm -f
RMDIR = rm -rf

CSRCS := $(wildcard *.c)
OBJS := $(CSRCS:%.c=$(PLATFORM_OUT_DIR)/%.o)
DEPS := $(CSRCS:%.c=$(PLATFORM_OUT_DIR)/%.d)

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(MAKECMDGOALS),mkdbg)
ifdef DEPS
-include $(DEPS)
endif
endif
endif

$(IOTA_DEVFW_LIB): $(OBJS)
	@mkdir -p $(LIBDIR)
	$(AR) ru $@ $^

$(OBJS): $(PLATFORM_OUT_DIR)/%.o : %.c | dirs
	$(CC) $(CFLAGS) -c $< -o $@

dirs:
	@mkdir -p $(dir $(OBJS))

all: $(OBJS) $(IOTA_DEVFW_LIB)

clean:
	$(RMDIR) $(LIBIOTA_OUT_DIR)
	$(RM) $(IOTA_DEVFW_LIB)

mkdbg:
	@echo pwd=`pwd`
	@echo TARGET = $(TARGET)
	@echo AR6002_REV = $(AR6002_REV)
	@echo ROMDIR = $(ROMDIR)
	@echo IOTA_DEVFW_LIB = $(IOTA_DEVFW_LIB)
	@echo SUBDIRS = $(SUBDIRS)
	@echo CSRCS = $(CSRCS)
	@echo OBJS = $(OBJS)
	@echo DEPS = $(DEPS)
	@echo CC = $(CC) at `which $(CC)`
	@echo CFLAGS = $(CFLAGS)
