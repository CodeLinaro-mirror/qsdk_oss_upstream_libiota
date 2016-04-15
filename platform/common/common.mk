# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

PLATFORM_COMMON_OUT_DIR := $(ARCH_OUT_DIR)/platform/common
PLATFORM_COMMON_SRC_DIR := $(IOTA_ROOT)/platform/common

PLATFORM_COMMON_SOURCES := $(wildcard $(PLATFORM_COMMON_SRC_DIR)/*.c)
PLATFORM_COMMON_OBJECTS := $(addprefix $(PLATFORM_COMMON_OUT_DIR)/,$(notdir $(PLATFORM_COMMON_SOURCES:.c=.o)))

$(PLATFORM_COMMON_OUT_DIR):
	@mkdir -p $@

$(PLATFORM_COMMON_OUT_DIR)/%.o: $(PLATFORM_COMMON_SRC_DIR)/%.c | $(PLATFORM_COMMON_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(PLATFORM_COMMON_OBJECTS:.o=.d)
