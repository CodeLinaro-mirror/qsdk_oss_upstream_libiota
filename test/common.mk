# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

include $(DEPTH)/platform/host/common.mk

TEST_OUT_DIR := $(ARCH_OUT_DIR)/test
TEST_SRC_DIR := $(IOTA_ROOT)/test

TEST_SOURCES := $(wildcard $(TEST_SRC_DIR)/*.cc)
TEST_OBJECTS := $(addprefix $(TEST_OUT_DIR)/,$(notdir $(TEST_SOURCES:.cc=.o)))

TEST_RUNNER_BIN := $(TEST_OUT_DIR)/gtest_runner

TEST_LIBS += -pthread
TEST_LIBS += $(PLATFORM_LIBS)

TEST_INCLUDES := $(INCLUDE_PATHS)
TEST_INCLUDES += -I$(LIBGTEST_INCLUDE_DIR)

$(TEST_OUT_DIR):
	@mkdir -p $@

$(TEST_OUT_DIR)/%.o: $(TEST_SRC_DIR)/%.cc | $(TEST_OUT_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_INCLUDES) -c -o $@ $<

$(TEST_RUNNER_BIN): \
  $(TEST_OBJECTS) \
  $(PLATFORM_OBJECTS) \
  $(LIBIOTA_STATIC_LIB) \
  $(LIBGTEST) \
  | $(TEST_OUT_DIR)
	$(CXX) -o $@ $^ $(TEST_LIBS)

-include $(TEST_OBJECTS:.o=.d)
