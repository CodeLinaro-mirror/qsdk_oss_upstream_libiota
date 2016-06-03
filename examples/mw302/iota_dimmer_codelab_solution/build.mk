# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# Set the name of your project here.
exec-y += iota_dimmer_codelab_solution
iota_dimmer_codelab_solution-cflags-y := -I$(d)/. --std=c99
iota_dimmer_codelab_solution-lflags-y := --specs=nosys.specs
iota_dimmer_codelab_solution-objs-y := main.c
