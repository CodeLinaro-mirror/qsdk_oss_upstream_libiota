# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

DEPTH := .

include $(DEPTH)/build/common.mk

all: $(LIBIOTA_STATIC_LIB)

clean:
	rm -rf $(DEPTH)/out

.PHONY: all clean
.DEFAULT_GOAL := all
