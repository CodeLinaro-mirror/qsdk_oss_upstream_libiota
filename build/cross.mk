# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

define cross-setup-clang-3.6
.PHONY: $(1)-asan
ifneq (,$$(findstring $(1)-asan,$<$(MAKECMDGOALS)))
ARCH ?= host-clang-asan
EXTRA_CFLAGS += -fsanitize=address
EXTRA_CFLAGS += -fno-omit-frame-pointer
EXTRA_LDFLAGS += -fsanitize=address
ASAN_SYMBOLIZER_PATH := $(shell which llvm-symbolizer-3.6 2>/dev/null)
export ASAN_SYMBOLIZER_PATH
# Heapcheck interacts poorly with asan.
HEAPCHECK := 
endif
.PHONY: $(1)
ifneq (,$$(findstring $(1),$<$(MAKECMDGOALS)))
ARCH ?= host-clang
CC := clang-3.6
CXX := clang++-3.6
endif
endef

$(eval $(call cross-setup-clang-3.6,cross-clang))
