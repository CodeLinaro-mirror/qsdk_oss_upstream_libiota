# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

ARCH := host

IOTA_ROOT := $(abspath $(DEPTH))
OUT_DIR := $(IOTA_ROOT)/out
ARCH_OUT_DIR := $(OUT_DIR)/$(ARCH)

CFLAGS += -Wall
CFLAGS += -Werror
CFLAGS += -Os
CFLAGS += -fno-builtin
CFLAGS += -ffunction-sections
CFLAGS += -fdata-sections
CFLAGS += -MMD

CFLAGS += $(EXTRA_CFLAGS)

export IOTA_ROOT

INCLUDE_PATHS += -I$$IOTA_ROOT
INCLUDE_PATHS += -I$$IOTA_ROOT/include

include $(DEPTH)/third_party/common.mk
include $(DEPTH)/src/common.mk
