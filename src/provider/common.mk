# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

PROVIDER_COMMON_OUT_DIR := $(ARCH_OUT_DIR)/src/provider
PROVIDER_COMMON_SRC_DIR := $(IOTA_ROOT)/src/provider

PROVIDER_COMMON_SOURCES := $(wildcard $(PROVIDER_COMMON_SRC_DIR)/*.c)
PROVIDER_COMMON_OBJECTS := $(addprefix $(PROVIDER_COMMON_OUT_DIR)/,$(notdir $(PROVIDER_COMMON_SOURCES:.c=.o)))

$(PROVIDER_COMMON_OUT_DIR):
	@mkdir -p $@

$(PROVIDER_COMMON_OUT_DIR)/%.o: $(PROVIDER_COMMON_SRC_DIR)/%.c | $(PROVIDER_COMMON_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(PROVIDER_COMMON_OBJECTS:.o=.d)

