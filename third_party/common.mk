# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

THIRD_PARTY_OUT_DIR := $(ARCH_OUT_DIR)/third_party
THIRD_PARTY_SRC_DIR := $(IOTA_ROOT)/third_party

# GTEST

LIBGTEST_OUT_DIR := $(THIRD_PARTY_OUT_DIR)/googletest/googletest
LIBGTEST_DIR := $(THIRD_PARTY_SRC_DIR)/googletest/googletest

LIBGTEST_INCLUDE_DIR := $(LIBGTEST_DIR)/include

LIBGTEST_SOURCES := $(LIBGTEST_DIR)/src/gtest-all.cc
LIBGTEST_OBJECTS := $(LIBGTEST_OUT_DIR)/gtest-all.o
LIBGTEST := $(LIBGTEST_OUT_DIR)/libgtest.a

$(LIBGTEST_OUT_DIR):
	echo "making " $@
	@mkdir -p $@

$(LIBGTEST_OUT_DIR)/%.o: $(LIBGTEST_DIR)/src/%.cc | $(LIBGTEST_OUT_DIR)
	$(CXX) $(CXXFLAGS) -isystem $(LIBGTEST_INCLUDE_DIR) -I$(LIBGTEST_DIR) -pthread -c -o $@ $<

$(LIBGTEST): $(LIBGTEST_OBJECTS) | $(LIBGTEST_OUT_DIR)
	$(AR) -rv $@ $^

-include $(LIBGTEST_OBJECTS:.o=.d)

# JSMN

CFLAGS += -DJSMN_PARENT_LINKS
CXXFLAGS += -DJSMN_PARENT_LINKS

JSMN_OUT_DIR := $(THIRD_PARTY_OUT_DIR)/jsmn
JSMN_SRC_DIR := $(THIRD_PARTY_SRC_DIR)/jsmn

JSMN_SOURCES := $(JSMN_SRC_DIR)/jsmn.c
JSMN_OBJECTS := $(addprefix $(JSMN_OUT_DIR)/,$(notdir $(JSMN_SOURCES:.c=.o)))

$(JSMN_OUT_DIR):
	@mkdir -p $@

$(JSMN_OUT_DIR)/%.o: $(JSMN_SRC_DIR)/%.c | $(JSMN_OUT_DIR)
	$(CC) $(CFLAGS) -I$(JSMN_SRC_DIR) -c -o $@ $<

-include $(JSMN_OBJECTS:.o=.d)
