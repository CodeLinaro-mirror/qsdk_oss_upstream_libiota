# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.


libs-y += libiota-example-framework

libiota-example-framework-cflags-y += $(libiota-cflags-y)
libiota-example-framework-objs-y += dev_framework.c
