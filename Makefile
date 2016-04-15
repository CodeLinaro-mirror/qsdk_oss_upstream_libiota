# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

DEPTH := .

include $(DEPTH)/build/common.mk

all: $(LIBIOTA_STATIC_LIB)

clean:
	rm -rf $(DEPTH)/out

test:
	make -C $(DEPTH)/test

# Clang-Format changes in the code.
#  https://llvm.org/svn/llvm-project/cfe/trunk/tools/clang-format/git-clang-format
clang-format:
	git clang-format --style=file

clang-format-all:
	clang-format -style=file -i \
	  $$(find src examples include test \
	    \( -name "*.h" -o -name "*.c" -o -name "*.cc" \))

.PHONY: all clean test
.DEFAULT_GOAL := all
