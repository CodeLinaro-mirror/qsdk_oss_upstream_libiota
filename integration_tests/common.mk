#
# Copyright 2016 Google Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

include $(IOTA_ROOT)/build/common.mk
include $(IOTA_ROOT)/integration_tests/host/host_Dummy/Makefile

AUTOTEST_ROOT := $(IOTA_ROOT)/../autotest
AUTOTEST_OUT_DIR := $(OUT_DIR)/autotest
AUTOTEST_TEST_DIR := $(IOTA_ROOT)/autotest

autotest: autotest_dirs integration_binaries

autotest_dirs:
	mkdir -p $(AUTOTEST_OUT_DIR)
	rsync -r $(AUTOTEST_ROOT)/* $(AUTOTEST_OUT_DIR)
	rsync -r $(AUTOTEST_TEST_DIR)/* $(AUTOTEST_OUT_DIR)

test_additional_autotest_utilities: autotest_dirs
	python $(AUTOTEST_OUT_DIR)/utils/linux_host_utils_test.py

integration_tests: autotest_dirs test_additional_autotest_utilities

all_tests: test integration_tests
