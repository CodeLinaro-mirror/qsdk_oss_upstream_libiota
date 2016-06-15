# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# Disable all builtin rules first as we don't use any of them (we define all
# rules/targets ourselves), nor do we want to rely on them.
MAKEFLAGS += --no-builtin-rules
.SUFFIXES:

DEPTH := .

include $(DEPTH)/build/common.mk
include $(DEPTH)/test/common.mk

all: lib tests

lib: $(LIBIOTA_STATIC_LIB)
tests: $(TEST_RUNNER_BIN)

install::
	mkdir -p $(DESTDIR)$(INCLUDEDIR)
	set -e; \
	cd $(IOTA_ROOT)/include; \
	for d in `find iota/ -type d`; do \
		mkdir -p $(DESTDIR)$(INCLUDEDIR)/$$d; \
		install -m 644 $$d/*.h $(DESTDIR)$(INCLUDEDIR)/$$d/; \
	done

uninstall::
	rm -rf "$(DESTDIR)$(INCLUDEDIR)/iota/"

# TODO(vapier): Once we start branching/tagging, switch to "describe".  b/29054239
#PV = $$(git describe HEAD)
PV = 0-$$(git rev-parse --short HEAD)
PN = libiota
P = $(PN)-$(PV)
dist:
	git archive --prefix=$(P)/ HEAD | xz > $(P).tar.xz

clean:
	rm -rf $(OUT_DIR)

test: $(TEST_RUNNER_BIN)
	HEAPCHECK=$(HEAPCHECK) $(QEMU) $(TEST_RUNNER_BIN) $(TEST_FLAGS)
# Common alias in the open source build world.
check: test

# Clang-Format changes in the code.
# https://llvm.org/svn/llvm-project/cfe/trunk/tools/clang-format/git-clang-format
clang-format:
	git clang-format --style=file

clang-format-all:
	clang-format -style=file -i \
	  $$(find src examples platform include test \
	    \( -name "*.h" -o -name "*.c" -o -name "*.cc" \))

.PHONY: all check clean dist install lib test tests uninstall
.DEFAULT_GOAL := all
