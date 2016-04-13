# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

EXAMPLE_HOST_PROVIDER_OUT_DIR := $(ARCH_OUT_DIR)/providers
EXAMPLE_HOST_PROVIDER_SRC_DIR := $(IOTA_ROOT)/examples/host/provider

EXAMPLE_HOST_PROVIDER_SOURCES := $(wildcard $(EXAMPLE_HOST_PROVIDER_SRC_DIR)/*.c)
EXAMPLE_HOST_PROVIDER_OBJECTS := $(addprefix $(EXAMPLE_HOST_PROVIDER_OUT_DIR)/,$(notdir $(EXAMPLE_HOST_PROVIDER_SOURCES:.c=.o)))

EXAMPLE_HOST_PROVIDER_LIBS += $(shell pkg-config --libs libcurl)

$(EXAMPLE_HOST_PROVIDER_OUT_DIR):
	@mkdir -p $@

$(EXAMPLE_HOST_PROVIDER_OUT_DIR)/%.o: $(EXAMPLE_HOST_PROVIDER_SRC_DIR)/%.c | $(EXAMPLE_HOST_PROVIDER_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(EXAMPLE_HOST_PROVIDER_OBJECTS:.o=.d)
