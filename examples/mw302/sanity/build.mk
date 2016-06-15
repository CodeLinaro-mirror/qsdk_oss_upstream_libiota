# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

exec-y += iota_sanity
iota_sanity-cflags-y := -I$(d)/. -std=c99
iota_sanity-lflags-y := --specs=nosys.specs
iota_sanity-objs-y := $(notdir $(wildcard sdk/libiota/examples/mw302/sanity/*.c))
