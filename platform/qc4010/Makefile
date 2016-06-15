# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

default: all

LIBIOTA_ROOT_DIR := ../..

include qc_common.mk

LIBIOTA_LIB = $(LIBDIR)/libiota.a

CFLAGS = $(IOTA_COPTS) $(IOTA_DEFINES) $(IOTA_INCLUDES)

CC = xt-xcc
AR = xt-ar
RM = rm -f

LIBIOTA_SRC_DIRS := src
LIBIOTA_SRC_DIRS += src/trait
LIBIOTA_SRC_DIRS += src/trait/gen
LIBIOTA_SRC_DIRS += src/cloud
LIBIOTA_SRC_DIRS += src/provider
LIBIOTA_SRC_DIRS += third_party/jsmn

CSRCS := $(wildcard *.c) \
         $(foreach dir, $(LIBIOTA_SRC_DIRS), \
           $(wildcard $(LIBIOTA_ROOT_DIR)/$(dir)/*.c))

OBJS := $(CSRCS:%.c=%.o)
DEPS := $(CSRCS:%.c=%.d)

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(MAKECMDGOALS),mkdbg)
ifdef DEPS
-include $(DEPS)
endif
endif
endif

$(LIBIOTA_LIB): $(OBJS)
	@mkdir -p $(LIBDIR)
	$(AR) ru $@ $^

all: $(OBJS) $(LIBIOTA_LIB)

clean:
	$(foreach d, $(SUBDIRS), make -C $(d) clean;)
	$(RM) *.o
	$(RM) $(foreach dir, $(LIBIOTA_SRC_DIRS), \
		$(wildcard $(LIBIOTA_ROOT_DIR)/$(dir)/*.o))
	$(RM) $(LIBIOTA_LIB)

mkdbg:
	@echo pwd=`pwd`
	@echo TARGET = $(TARGET)
	@echo AR6002_REV = $(AR6002_REV)
	@echo ROMDIR = $(ROMDIR)
	@echo LIBIOTA_LIB = $(LIBIOTA_LIB)
	@echo SUBDIRS = $(SUBDIRS)
	@echo CSRCS = $(CSRCS)
	@echo OBJS = $(OBJS)
	@echo DEPS = $(DEPS)
	@echo CC = $(CC) at `which $(CC)`
	@echo CFLAGS = $(CFLAGS)
