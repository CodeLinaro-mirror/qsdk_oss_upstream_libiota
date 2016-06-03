# Copyright 2016 The Weave Authors.All rights reserved.
# Use of this source code is governed by a BSD - style license that can be
# found in the LICENSE file.

# We force enable execute-in-place to run code from flash and free up valuable
# heap space.  The flag primarily changes the linker script.
ifndef XIP
$(info Force enabling XIP for libiota)
XIP=1
export XIP
endif

# Convert a Major.Minor version format to a number.
MWSDK_API_VERSION=$(subst .,,$(SDK_VERSION_INTERNAL))

IOTA_DEBUG_FLAG = $(shell grep -q 'CONFIG_DEBUG_BUILD=y' .config || echo -DNDEBUG)

libs-y += libiota libiota-platform libiota-thirdparty-jsmn

LIBIOTA_ROOT_DIR_REL := ../..

global-cflags-y += \
                   -I $(d)/$(LIBIOTA_ROOT_DIR_REL)/include \
                   -I $(d)/$(LIBIOTA_ROOT_DIR_REL) \
                   -D__FREERTOS \
                   -DMWSDK_API_VERSION=$(MWSDK_API_VERSION) \
                   $(IOTA_DEBUG_FLAG)

libiota-cflags-y += -std=c99 -DJSMN_PARENT_LINKS -DJSMN_SHORT_TOKENS
libiota-platform-cflags-y += $(libiota-cflags-y)
libiota-thirdparty-jsmn-cflags-y += $(libiota-cflags-y)

LIBIOTA_SRC_DIRS := src \
                    src/trait \
                    src/trait/gen \
                    src/cloud \
                    src/provider

# Only relative path of files names work for linking while wildcard call works
# only for relative path from root dir.
LIBIOTA_SRC_FILES = $(foreach dir, $(LIBIOTA_SRC_DIRS), \
                      $(foreach file, $(notdir $(wildcard sdk/libiota/$(dir)/*.c)),\
                        $(LIBIOTA_ROOT_DIR_REL)/$(dir)/$(file)))
libiota-objs-y := $(LIBIOTA_SRC_FILES)

LIBIOTA_PLATFORM_SRC_FILES := $(notdir $(wildcard $(d)/*.c))
libiota-platform-objs-y := $(LIBIOTA_PLATFORM_SRC_FILES)

LIBIOTA_THIRDPARTY_JSMN_SRC := $(LIBIOTA_ROOT_DIR_REL)/third_party/jsmn
libiota-thirdparty-jsmn-objs-y := $(LIBIOTA_THIRDPARTY_JSMN_SRC)/jsmn.c
