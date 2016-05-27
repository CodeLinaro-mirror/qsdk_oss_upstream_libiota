# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

HEAPCHECK ?= normal

CROSS_COMPILE ?=
define override_var
ifneq ($(filter undefined default,$(origin $1)),)
$1 = $$(CROSS_COMPILE)$2
endif
endef
$(eval $(call override_var,AR,ar))
$(eval $(call override_var,CC,gcc))
$(eval $(call override_var,CXX,g++))
$(eval $(call override_var,OBJDUMP,objdump))
$(eval $(call override_var,OBJCOPY,objcopy))
$(eval $(call override_var,PKG_CONFIG,pkg-config))
$(eval $(call override_var,RANLIB,ranlib))
$(eval $(call override_var,STRIP,strip))

include $(DEPTH)/build/cross.mk

ARCH ?= host

IOTA_ROOT := $(abspath $(DEPTH))
OUT_DIR := $(IOTA_ROOT)/out
ARCH_OUT_DIR := $(OUT_DIR)/$(ARCH)

DESTDIR ?=
PREFIX ?= /usr
INCLUDEDIR ?= $(PREFIX)/include
LIBSUBDIR ?= lib
LIBDIR ?= $(PREFIX)/$(LIBSUBDIR)

COMMON_FLAGS += -Wall
COMMON_FLAGS += -Werror
COMMON_FLAGS += -Os
COMMON_FLAGS += -fno-builtin
COMMON_FLAGS += -ffunction-sections
COMMON_FLAGS += -fdata-sections
COMMON_FLAGS += -fstack-usage
COMMON_FLAGS += $(EXTRA_COMMON_FLAGS)

CFLAGS += $(COMMON_FLAGS)
CFLAGS += -std=gnu99
CFLAGS += $(EXTRA_CFLAGS)

CXXFLAGS += $(COMMON_FLAGS)
CXXFLAGS += -std=c++11
CXXFLAGS += $(EXTRA_CXXFLAGS)

LDFLAGS += $(EXTRA_LDFLAGS)

export IOTA_ROOT

CPPFLAGS += -MMD
CPPFLAGS += -I$$IOTA_ROOT
CPPFLAGS += -I$$IOTA_ROOT/include

COMPILE.cc = $(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<
COMPILE.cxx = $(CXX) $(CXXFLAGS) $(CPPFLAGS) -c -o $@ $<

LINK.a = $(AR) rcs $@ $^
LINK.cc = $(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)
LINK.cxx = $(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

include $(DEPTH)/third_party/common.mk
include $(DEPTH)/src/common.mk
