# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

define cross-setup-clang
.PHONY: $(1)$(2)-asan
ifneq (,$$(filter $(1)$(2)-asan,$<$(MAKECMDGOALS)))
ARCH ?= host-clang$(2)-asan
EXTRA_CFLAGS += -fsanitize=address
EXTRA_CFLAGS += -fno-omit-frame-pointer
EXTRA_LDFLAGS += -fsanitize=address
ASAN_SYMBOLIZER_PATH := $(shell which llvm-symbolizer$(2) 2>/dev/null)
export ASAN_SYMBOLIZER_PATH
# Heapcheck interacts poorly with asan.
HEAPCHECK :=
endif
.PHONY: $(1)$(2)
ifneq (,$$(filter $(1)$(2),$<$(MAKECMDGOALS)))
ARCH ?= host-clang$(2)
CC := clang$(2)
CXX := clang++$(2)
endif
endef

$(eval $(call cross-setup-clang,cross-clang))
$(eval $(call cross-setup-clang,cross-clang,-3.6))

# Logic to easily run cross-compiling tests.

CROSS_ROOT := $(CURDIR)/build/cross
CROSS_FLAGS :=
DOWNLOAD_CROSS_TOOLCHAINS := no
QEMU_BASE := $(CROSS_ROOT)/app-emulation/qemu/usr/bin

define cross-setup-gcc
.PHONY: $(1)
ifneq (,$$(filter $(1),$$(MAKECMDGOALS)))
CHOST := $(2)
BOARD := $(3)
DOWNLOAD_CROSS_TOOLCHAINS := $$(CHOST) $$(BOARD)
ARCH := $$(BOARD)
CROSS := $$(CROSS_ROOT)/$$(CHOST)/bin/$$(CHOST)-
SYSROOT := $$(CROSS_ROOT)/$$(BOARD)
CC := $$(CROSS)gcc
CXX := $$(CROSS)g++
AR := $$(CROSS)ar
CROSS_FLAGS += $(5)
QEMU := ./build/qemu.sh $$(QEMU_BASE)/$(4) -L $$(SYSROOT)
# The cross-sysroots don't include tcmalloc.
HEAPCHECK :=
endif
endef

# Whitespace matters with arguments, so we can't make this more readable :/.
$(eval $(call cross-setup-gcc,cross-arm,armv7a-cros-linux-gnueabi,arm-generic-full,qemu-arm,-mhard-float))
$(eval $(call cross-setup-gcc,cross-mipsel,mipsel-cros-linux-gnu,mipsel-o32-generic-full,qemu-mipsel))
$(eval $(call cross-setup-gcc,cross-x86,i686-pc-linux-gnu,x86-generic-full,qemu-i386))
$(eval $(call cross-setup-gcc,cross-x86_64,x86_64-cros-linux-gnu,amd64-generic-full,qemu-x86_64))

ifneq ($(DOWNLOAD_CROSS_TOOLCHAINS),no)
ifeq (,$(wildcard $(SYSROOT)))
CROSS_FETCH_OUT := $(shell ./build/get_cross.sh $(DOWNLOAD_CROSS_TOOLCHAINS) >&2)
endif
endif
ifneq ($(SYSROOT),)
CROSS_FLAGS += --sysroot $(SYSROOT)
endif
CC += $(CROSS_FLAGS)
CXX += $(CROSS_FLAGS)
