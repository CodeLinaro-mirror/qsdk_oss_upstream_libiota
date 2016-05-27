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
ifneq ($(HEAPCHECK),)
# For heapcheck
TEST_LIBS += -ltcmalloc
endif

TEST_INCLUDES := -I$(LIBGMOCK_INCLUDE_DIR)
TEST_INCLUDES += -I$(LIBGTEST_INCLUDE_DIR)

$(TEST_OUT_DIR):
	@mkdir -p $@

$(TEST_OUT_DIR)/%.o: CPPFLAGS += $(TEST_INCLUDES)
$(TEST_OUT_DIR)/%.o: $(TEST_SRC_DIR)/%.cc | $(TEST_OUT_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c -o $@ $<

$(TEST_RUNNER_BIN): \
  $(TEST_OBJECTS) \
  $(PLATFORM_OBJECTS) \
  $(LIBIOTA_STATIC_LIB) \
  $(LIBGMOCK) \
  $(LIBGTEST) \
  | $(TEST_OUT_DIR)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^ $(TEST_LIBS)

-include $(TEST_OBJECTS:.o=.d)

###
# coverage
# This runs coverage against unit tests, invoke with "make coverage".
# Output "homepage" is $(ARCH_OUT_DIR)/coverage_html/index.html
# Building with the standard -Os will result in incorrect coverage data.
# https://gcc.gnu.org/onlinedocs/gcc/Gcov-and-Optimization.html

coverage: CFLAGS += --coverage -O0
coverage: CXXFLAGS += --coverage -O0
coverage: TEST_LIBS += --coverage

run_coverage: test
	lcov --capture --directory $(ARCH_OUT_DIR) --output-file $(ARCH_OUT_DIR)/coverage.info
	lcov -b . --remove $(ARCH_OUT_DIR)/coverage.info "*/third_party/*" "/usr/include/*" "*/test/*" -o $(ARCH_OUT_DIR)/coverage_filtered.info
	genhtml $(ARCH_OUT_DIR)/coverage_filtered.info --output-directory $(ARCH_OUT_DIR)/coverage_html

coverage: run_coverage

.PHONY : coverage run_coverage
