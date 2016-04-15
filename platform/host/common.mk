# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

include $(IOTA_ROOT)/platform/common/common.mk

PLATFORM_OUT_DIR := $(ARCH_OUT_DIR)/platform/host
PLATFORM_SRC_DIR := $(IOTA_ROOT)/platform/host

PLATFORM_SOURCES := $(wildcard $(PLATFORM_SRC_DIR)/*.c)
PLATFORM_OBJECTS := $(addprefix $(PLATFORM_OUT_DIR)/,$(notdir $(PLATFORM_SOURCES:.c=.o)))

PLATFORM_OBJECTS += $(PLATFORM_COMMON_OBJECTS)

PLATFORM_LIBS += -lcurl

$(PLATFORM_OUT_DIR):
	@mkdir -p $@

$(PLATFORM_OUT_DIR)/%.o: $(PLATFORM_SRC_DIR)/%.c | $(PLATFORM_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(PLATFORM_OBJECTS:.o=.d)
