#!/bin/bash
# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# We need to unpack the args, find the ELF interp, and disable the ld.so.cache.
# This is super dirty/ugly, so don't mess with it too much.
#
# We expect the args to look like:
# <path to qemu> -L <path to sysroot> <program to run> [programs args]

sysroot=$3
prog=$4
interp=$(
	LC_MESSAGES=C readelf -l "${prog}" | \
		sed -n \
			-e '/Requesting program interpreter/{ s,^[^:]*: *,,; s,\] *$,,; p }'
)

args=( "${@:1:3}" )
if [[ -n ${interp} ]]; then
	args+=( "${sysroot}${interp}" --inhibit-cache )
fi
args+=( "${@:4}" )

exec "${args[@]}"
