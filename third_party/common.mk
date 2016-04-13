# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

THIRD_PARTY_OUT_DIR := $(ARCH_OUT_DIR)/third_party
THIRD_PARTY_SRC_DIR := $(IOTA_ROOT)/third_party

JSMN_OUT_DIR := $(THIRD_PARTY_OUT_DIR)/jsmn
JSMN_SRC_DIR := $(THIRD_PARTY_SRC_DIR)/jsmn

JSMN_SOURCES := $(JSMN_SRC_DIR)/jsmn.c
JSMN_OBJECTS := $(addprefix $(JSMN_OUT_DIR)/,$(notdir $(JSMN_SOURCES:.c=.o)))

$(JSMN_OUT_DIR):
	@mkdir -p $@

$(JSMN_OUT_DIR)/%.o: $(JSMN_SRC_DIR)/%.c | $(JSMN_OUT_DIR)
	$(CC) $(CFLAGS) -I$(JSMN_SRC_DIR) -c -o $@ $<

-include $(JSMN_OBJECTS:.o=.d)
