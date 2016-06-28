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

include $(LIBIOTA_ROOT_DIR)/platform/qc4010/qc_common.mk
include $(LIBIOTA_ROOT_DIR)/examples/qc4010/common.mk

LIGHT_OUT = $(IMAGEDIR)/iota_light.out
LIGHT_LIB = $(LIBDIR)/libiota_light.a

CFLAGS += $(IOTA_COPTS)
CFLAGS += $(IOTA_DEFINES)
CFLAGS += $(IOTA_INCLUDES)

CSRCS := $(wildcard *.c)
OBJS := $(CSRCS:%.c=%.o)
DEPS := $(CSRCS:%.c=%.d)

$(LIGHT_LIB): $(OBJS)
	@mkdir -p $(LIBDIR)
	$(AR) ru $@ $^

$(LIGHT_OUT): iotalibs $(COMMON_LIBS) $(LDS)
	@mkdir -p $(IMAGEDIR)
	$(CC) -Wl,--start-group $(LIGHT_LIB) $(COMMON_LIBS) -Wl,--end-group -o $@ $(LDFLAGS)

all: iotalibs $(OBJS) $(LIGHT_LIB) $(LIGHT_OUT)

clean:
	$(RM) *.o ../common/*.o
	$(MAKE) -C $(LIBIOTA_ROOT_DIR)/platform/qc4010 clean
	$(MAKE) -C $(LIBIOTA_ROOT_DIR)/examples/qc4010/common clean
	$(RM) $(LIGHT_LIB)
	$(RM) $(LIGHT_OUT)

mkdbg:
	@echo pwd=`pwd`
	@echo TARGET = $(TARGET)
	@echo AR6002_REV = $(AR6002_REV)
	@echo ROMDIR = $(ROMDIR)
	@echo LIGHT_OUT = $(LIGHT_OUT)
	@echo LIGHT_LIB = $(LIGHT_LIB)
	@echo CSRCS = $(CSRCS)
	@echo OBJS = $(OBJS)
	@echo DEPS = $(DEPS)
	@echo LIBS = $(LIBS)
	@echo CC = $(CC) at `which $(CC)`
	@echo CFLAGS = $(CFLAGS)
	@echo LDFLAGS = $(LDFLAGS)
