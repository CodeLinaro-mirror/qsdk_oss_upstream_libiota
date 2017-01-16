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

"""Methods to exercise test for light device traits."""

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


def test_light_on(tctxt):
  cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'on')
  return tctxt.weave_client_send_and_expect(cmd, [r'\[.*\] turning light on'])


def test_light_off(tctxt):
  cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'off')
  return tctxt.weave_client_send_and_expect(cmd, [r'\[.*\] turning light off'])


def get_brightness_cmd(val):
  return test_context.weave_cmd_arg_constructor('brightness', 'brightness',
                                                str(val))


def check_brightness_success(tctxt, val):
  cmd = get_brightness_cmd(val)
  return tctxt.weave_client_send_and_expect(cmd, [r'\[.*\] Bright'])


def check_brightness_lighton(tctxt, val):
  cmd = get_brightness_cmd(val)
  return tctxt.weave_client_send_and_expect(
      cmd,
      [r'\[.*\] Brightness is non-zero, turning light on.',
       r'\[.*\] turning light on'])


def check_brightness_lightoff(tctxt, val):
  cmd = get_brightness_cmd(val)
  return tctxt.weave_client_send_and_expect(
      cmd,
      [r'\[.*\] Brightness is zero, turning light off.',
       r'\[.*\] turning light off'])


def get_colortemp_cmd(val):
  return test_context.weave_cmd_arg_constructor('colorTemp', 'colorTemp',
                                                str(val))


def check_colortemp_success(tctxt, val):
  cmd = get_colortemp_cmd(val)
  return tctxt.weave_client_send_and_expect(
      cmd,
      [r'\[.*\] ColorTemp: ' + str(val),
       r'\[.*\] ColorMode: colorTemp'])


def check_colortemp_failure(tctxt, val):
  cmd = get_colortemp_cmd(val)
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] ColorTemp: ' + str(val) + ' out of specified bounds'])


def get_colorxy_cmd(x, y):
  return test_context.weave_cmd_arg_constructor(
      'colorXy', 'colorSetting',
      '{\"colorX": ' + str(x) + ', \"colorY\": ' + str(y) + '}')


def check_colorxy_success(tctxt, x, y):
  cmd = get_colorxy_cmd(x, y)
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] ColorXy.*100:',
            r'\[.*\] ColorMode: colorXy'])


def check_colorxy_success_outside_rgb(tctxt, x, y, expected_x, expected_y):
  cmd = get_colorxy_cmd(x, y)
  # pylint: disable=anomalous-backslash-in-string
  return tctxt.weave_client_send_and_expect(
      cmd, [r'\[.*\] ColorXy.*100:.* not within RGB triangle',
            r'\[.*\] ColorXy.*100: \(' + expected_x + ',' + expected_y + '\)',
            r'\[.*\] ColorMode: colorXy'])
