# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

DEPTH := ../../..

$(info ARG)
include $(DEPTH)/build/common.mk
include $(DEPTH)/examples/host/provider/common.mk

EXAMPLE := light

EXAMPLE_OUT_DIR := $(ARCH_OUT_DIR)/examples/$(EXAMPLE)
EXAMPLE_SRC_DIR := $(IOTA_ROOT)/examples/host/$(EXAMPLE)

EXAMPLE_BIN := $(EXAMPLE_OUT_DIR)/$(EXAMPLE)

all: $(EXAMPLE_BIN)

EXAMPLE_SOURCES := $(wildcard $(EXAMPLE_SRC_DIR)/*.c)
EXAMPLE_OBJECTS := $(addprefix $(EXAMPLE_OUT_DIR)/,$(notdir $(EXAMPLE_SOURCES:.c=.o)))

$(EXAMPLE_OUT_DIR):
	@mkdir -p $@

$(EXAMPLE_OUT_DIR)/%.o: $(EXAMPLE_SRC_DIR)/%.c | $(EXAMPLE_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

$(EXAMPLE_BIN): $(EXAMPLE_OBJECTS) $(EXAMPLE_HOST_PROVIDER_OBJECTS) $(LIBIOTA_STATIC_LIB)
	$(CC) $(CFLAGS) -o $@ $^ $(EXAMPLE_HOST_PROVIDER_LIBS)

.DEFAULT_GOAL := all
.PHONY: all clean

-include $(EXAMPLE_OBJECTS:.o=.d)
