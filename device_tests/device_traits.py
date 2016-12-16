# Copyright 2016 Google Inc. All rights reserved.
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

"""Test Methods to exercise device trait."""

import os
import sys

try:
  # pylint: disable=g-import-not-at-top
  import test_context
except ImportError:
  # Locate the libiota root directory and set up the python include path so
  # we can find the iota_certs library.
  IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
  sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

  # pylint: disable=g-import-not-at-top
  import test_context


def get_name_cmd(name):
  return test_context.weave_cmd_arg_constructor('device', 'name', name)


def check_name_success(tctxt, name):
  cmd = get_name_cmd(name)
  # Some platforms like marvell have a limit on the log message, so we may not
  # be able to print the entire string in the log.
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] Device Name set to', name[:32]])


def check_length_failure(tctxt, cmd):
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] Failed to copy string'])


def get_location_cmd(location):
  return test_context.weave_cmd_arg_constructor('device', 'location', location)


def check_location_success(tctxt, location):
  cmd = get_location_cmd(location)
  # Some platforms like marvell have a limit on the log message, so we may not
  # be able to print the entire string in the log.
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] Device Location set to', location[:32]])


def get_description_cmd(description):
  return test_context.weave_cmd_arg_constructor('device',
                                                'description',
                                                description)


def check_description_success(tctxt, description):
  cmd = get_description_cmd(description)
  # Some platforms like marvell have a limit on the log message, so we may not
  # be able to print the entire string in the log.
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] Device Description set to', description[:32]])

