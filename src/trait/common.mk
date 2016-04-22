# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

LIBIOTA_TRAIT_OUT_DIR := $(ARCH_OUT_DIR)/libiota/trait
LIBIOTA_TRAIT_SRC_DIR := $(IOTA_ROOT)/src/trait

include $(IOTA_ROOT)/src/trait/gen/common.mk

LIBIOTA_TRAIT_SOURCES := $(wildcard $(LIBIOTA_TRAIT_SRC_DIR)/*.c)
LIBIOTA_TRAIT_OBJECTS := $(addprefix $(LIBIOTA_TRAIT_OUT_DIR)/,$(notdir $(LIBIOTA_TRAIT_SOURCES:.c=.o)))

LIBIOTA_TRAIT_STATIC_LIB := $(LIBIOTA_TRAIT_OUT_DIR)/libiota.a

$(LIBIOTA_TRAIT_OUT_DIR):
	@mkdir -p $@

$(LIBIOTA_TRAIT_STATIC_LIB): $(LIBIOTA_TRAIT_OBJECTS) $(JSMN_OBJECTS) | $(LIBIOTA_TRAIT_OUT_DIR)
	$(AR) rcs $@ $^

$(LIBIOTA_TRAIT_OUT_DIR)/%.o: $(LIBIOTA_TRAIT_SRC_DIR)/%.c | $(LIBIOTA_TRAIT_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(LIBIOTA_TRAIT_OBJECTS:.o=.d)
