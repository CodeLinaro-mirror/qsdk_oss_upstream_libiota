# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

IOTA_ROOT ?= sdk/libiota
# Include the dev-framework example.
real-subdir-y += $(IOTA_ROOT)/examples/mw302/common

# Set the name of your project here.
exec-y += iota_dimmer_codelab
iota_dimmer_codelab-cflags-y := -I$(d)/. --std=c99
iota_dimmer_codelab-lflags-y := --specs=nosys.specs
iota_dimmer_codelab-objs-y := main.c
