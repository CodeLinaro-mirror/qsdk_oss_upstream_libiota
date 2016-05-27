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

GTEST_INCLUDES_ += -isystem $(LIBGTEST_INCLUDE_DIR)
GTEST_INCLUDES_ += -I$(LIBGTEST_DIR)

$(LIBGTEST_OUT_DIR):
	@mkdir -p $@

$(LIBGTEST_OUT_DIR)/%.o: CPPFLAGS += $(GTEST_INCLUDES_)
$(LIBGTEST_OUT_DIR)/%.o: $(LIBGTEST_DIR)/src/%.cc | $(LIBGTEST_OUT_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -pthread -c -o $@ $<

$(LIBGTEST): $(LIBGTEST_OBJECTS) | $(LIBGTEST_OUT_DIR)
	$(AR) -rv $@ $^

-include $(LIBGTEST_OBJECTS:.o=.d)

LIBGMOCK_OUT_DIR := $(THIRD_PARTY_OUT_DIR)/googletest/googlemock
LIBGMOCK_DIR := $(THIRD_PARTY_SRC_DIR)/googletest/googlemock

LIBGMOCK_INCLUDE_DIR := $(LIBGMOCK_DIR)/include

LIBGMOCK_SOURCES := $(LIBGMOCK_DIR)/src/gmock-all.cc
LIBGMOCK_OBJECTS := $(LIBGMOCK_OUT_DIR)/gmock-all.o
LIBGMOCK := $(LIBGMOCK_OUT_DIR)/libgmock.a

GMOCK_INCLUDES_ += $(GTEST_INCLUDES_)
GMOCK_INCLUDES_ += -isystem $(LIBGMOCK_INCLUDE_DIR)
GMOCK_INCLUDES_ += -I$(LIBGMOCK_DIR)

$(LIBGMOCK_OUT_DIR):
	@mkdir -p $@

$(LIBGMOCK_OUT_DIR)/%.o: CPPFLAGS += $(GMOCK_INCLUDES_)
$(LIBGMOCK_OUT_DIR)/%.o: $(LIBGMOCK_DIR)/src/%.cc | $(LIBGMOCK_OUT_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c -o $@ $<

$(LIBGMOCK): $(LIBGMOCK_OBJECTS) | $(LIBGMOCK_OUT_DIR)
	$(AR) -rv $@ $^

-include $(LIBGMOCK_OBJECTS:.o=.d)

# JSMN

CFLAGS += -DJSMN_PARENT_LINKS -DJSMN_SHORT_TOKENS
CXXFLAGS += -DJSMN_PARENT_LINKS -DJSMN_SHORT_TOKENS

JSMN_OUT_DIR := $(THIRD_PARTY_OUT_DIR)/jsmn
JSMN_SRC_DIR := $(THIRD_PARTY_SRC_DIR)/jsmn

JSMN_SOURCES := $(JSMN_SRC_DIR)/jsmn.c
JSMN_OBJECTS := $(addprefix $(JSMN_OUT_DIR)/,$(notdir $(JSMN_SOURCES:.c=.o)))

$(JSMN_OUT_DIR):
	@mkdir -p $@

$(JSMN_OUT_DIR)/%.o: CPPFLAGS += -I$(JSMN_SRC_DIR)
$(JSMN_OUT_DIR)/%.o: $(JSMN_SRC_DIR)/%.c | $(JSMN_OUT_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

-include $(JSMN_OBJECTS:.o=.d)
