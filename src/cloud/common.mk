# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

CLOUD_COMMON_OUT_DIR := $(ARCH_OUT_DIR)/src/cloud
CLOUD_COMMON_SRC_DIR := $(IOTA_ROOT)/src/cloud

CLOUD_COMMON_SOURCES := $(wildcard $(CLOUD_COMMON_SRC_DIR)/*.c)
CLOUD_COMMON_OBJECTS := $(addprefix $(CLOUD_COMMON_OUT_DIR)/,$(notdir $(CLOUD_COMMON_SOURCES:.c=.o)))

$(CLOUD_COMMON_OUT_DIR):
	@mkdir -p $@

$(CLOUD_COMMON_OUT_DIR)/%.o: $(CLOUD_COMMON_SRC_DIR)/%.c | $(CLOUD_COMMON_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(CLOUD_COMMON_OBJECTS:.o=.d)
