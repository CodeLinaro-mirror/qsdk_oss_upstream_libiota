# Copyright 2017 Google Inc. All rights reserved.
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

"""Status Code module."""

from enum import Enum


class StatusCode(Enum):
  SUCCESS = 'Success'
  CONNECTION_STATUS_UNKNOWN = 'Device connection status unknown'
  CONNECTION_STATUS_OFFLINE = 'Device is offline'
  CTS_TEST_TIMEOUT = 'CTS test did not complete in allotted time.'
  CTS_TEST_FAILED = 'CTS test failed. Check cts.log file for details.'
  SEARCH_PATTERN_NOT_FOUND = 'Search string not found'
  COMMAND_EXECUTOR_FAILURE = 'Failed to execute given command'


def is_success(status_code):
  return status_code == StatusCode.SUCCESS
