# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

IOTA_ROOT ?= sdk/libiota
# Include the dev-framework example.
real-subdir-y += $(IOTA_ROOT)/examples/mw302/common

exec-y += iota_light
iota_light-cflags-y := -I$(d)/. --std=c99
iota_light-lflags-y := --specs=nosys.specs
iota_light-objs-y := main.c
