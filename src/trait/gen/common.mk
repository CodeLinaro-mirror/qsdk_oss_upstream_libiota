# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

LIBIOTA_TRAIT_GEN_OUT_DIR := $(ARCH_OUT_DIR)/libiota/trait/gen
LIBIOTA_TRAIT_GEN_SRC_DIR := $(IOTA_ROOT)/src/trait/gen

LIBIOTA_TRAIT_GEN_SOURCES := $(wildcard $(LIBIOTA_TRAIT_GEN_SRC_DIR)/*.c)
LIBIOTA_TRAIT_GEN_OBJECTS := $(addprefix $(LIBIOTA_TRAIT_GEN_OUT_DIR)/,$(notdir $(LIBIOTA_TRAIT_GEN_SOURCES:.c=.o)))

LIBIOTA_TRAIT_GEN_STATIC_LIB := $(LIBIOTA_TRAIT_GEN_OUT_DIR)/libiota.a

$(LIBIOTA_TRAIT_GEN_OUT_DIR):
	mkdir -p $(LIBIOTA_TRAIT_GEN_OUT_DIR)

$(LIBIOTA_TRAIT_GEN_STATIC_LIB): $(LIBIOTA_TRAIT_GEN_OBJECTS) $(JSMN_OBJECTS) | $(LIBIOTA_TRAIT_GEN_OUT_DIR)
	$(AR) rcs $@ $^

$(LIBIOTA_TRAIT_GEN_OUT_DIR)/%.o: $(LIBIOTA_TRAIT_GEN_SRC_DIR)/%.c | $(LIBIOTA_TRAIT_GEN_OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c -o $@ $<

-include $(LIBIOTA_TRAIT_GEN_OBJECTS:.o=.d)
