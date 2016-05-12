# Copyright 2016 The Weave Authors.All rights reserved.
# Use of this source code is governed by a BSD - style license that can be
# found in the LICENSE file.

libs-y += libiota libiota-platform libiota-thirdparty-jsmn

LIBIOTA_ROOT_DIR_REL := ../..
LIBIOTA_ROOT_DIR_ABS := $(realpath .)

global-cflags-y += \
                   -I $(d)/$(LIBIOTA_ROOT_DIR_REL)/include \
                   -I $(d)/$(LIBIOTA_ROOT_DIR_REL) \
                   -D__FREERTOS

libiota-cflags-y += -std=c99 -DJSMN_PARENT_LINKS
libiota-platform-cflags-y += $(libiota-cflags-y)
libiota-thirdparty-jsmn-cflags-y += $(libiota-cflags-y)

LIBIOTA_SRC_DIRS := src \
                    src/trait \
                    src/trait/gen \
                    src/cloud \
                    src/provider

# Only relative path of files names work for linking while
# wildcard call works only for absolute path. So extract files
# names using wildcard / absolute path and then prefix the relative
# dir path for each file.
LIBIOTA_SRC_FILES = $(foreach dir, $(LIBIOTA_SRC_DIRS), \
                      $(foreach file, $(notdir $(wildcard $(LIBIOTA_ROOT_DIR_ABS)/sdk/libiota/$(dir)/*.c)),\
                        $(LIBIOTA_ROOT_DIR_REL)/$(dir)/$(file)))
libiota-objs-y := $(LIBIOTA_SRC_FILES)

LIBIOTA_PLATFORM_SRC_FILES := $(notdir $(wildcard \
                                       $(LIBIOTA_ROOT_DIR_ABS)/sdk/libiota/platform/mw302/*.c))
libiota-platform-objs-y := $(LIBIOTA_PLATFORM_SRC_FILES)

LIBIOTA_THIRDPARTY_JSMN_SRC := $(LIBIOTA_ROOT_DIR_REL)/third_party/jsmn
libiota-thirdparty-jsmn-objs-y := $(LIBIOTA_THIRDPARTY_JSMN_SRC)/jsmn.c
