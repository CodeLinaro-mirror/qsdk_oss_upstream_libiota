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

"""UnitTests for light device."""

import os
import sys
import unittest

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
import test_context
from test_context import TestContext


class TestLightMethods(unittest.TestCase):
  """TestCase class for light device."""

  @classmethod
  def setUpClass(cls):
    with open('/tmp/light.conf', 'r') as myfile:
      data = myfile.read().replace('\n', '')
      args = data.split(' ')
    cls.tctxt = TestContext(args)
    cls.tctxt.connect_to_wifi()
    cls.device_id = cls.tctxt.register()

  def setUp(self):
    self.tctxt = TestLightMethods.tctxt
    self.assertTrue(self.tctxt and self.tctxt.device_id and
                    self.tctxt.test_setup())

  def test_light_on(self):
    cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'on')
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] turning light on']))

  def test_light_off(self):
    cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'off')
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] turning light off']))

  def __get_brightness_cmd(self, val):
    return test_context.weave_cmd_arg_constructor('brightness', 'brightness',
                                                  str(val))

  def __check_brightness_success(self, val):
    cmd = self.__get_brightness_cmd(val)
    return self.tctxt.weave_client_send_and_expect(cmd, [r'\[.*\] Bright'])

  def __check_brightness_lighton(self, val):
    cmd = self.__get_brightness_cmd(val)
    return self.tctxt.weave_client_send_and_expect(
        cmd,
        [r'\[.*\] Brightness is non-zero, turning light on.',
         r'\[.*\] turning light on'])

  def __check_brightness_lightoff(self, val):
    cmd = self.__get_brightness_cmd(val)
    return self.tctxt.weave_client_send_and_expect(
        cmd,
        [r'\[.*\] Brightness is zero, turning light off.',
         r'\[.*\] turning light off'])

  def test_light_brightness(self):
    low_brightness = 0.0
    high_brightness = 1.0

    # low value check
    val = low_brightness + 0.01
    self.assertTrue(self.__check_brightness_success(val))

    # high value check
    val = high_brightness
    self.assertTrue(self.__check_brightness_success(val))

    # mid value check
    val = 0.5
    self.assertTrue(self.__check_brightness_success(val))

    # set brightness to 0 and check light off
    val = 0
    self.assertTrue(self.__check_brightness_lightoff(val))

    # set brightness to > 0 and check light on
    val = 0.3
    self.assertTrue(self.__check_brightness_lighton(val))

  def __get_colortemp_cmd(self, val):
    return test_context.weave_cmd_arg_constructor('colorTemp', 'colorTemp',
                                                  str(val))

  def __check_colortemp_success(self, val):
    cmd = self.__get_colortemp_cmd(val)
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] ColorTemp: ' + str(val),
              r'\[.*\] ColorMode: colorTemp'])

  def __check_colortemp_failure(self, val):
    cmd = self.__get_colortemp_cmd(val)
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] ColorTemp: ' + str(val) + ' out of specified bounds'])

  def test_light_colortemp(self):
    low_temp = 153
    high_temp = 500

    # lowest color temp check
    val = low_temp
    self.assertTrue(self.__check_colortemp_success(val))

    # less than lowest color temp check
    val = low_temp - 1
    self.assertTrue(self.__check_colortemp_failure(val))

    # mid value
    val = low_temp + (high_temp - low_temp) / 2
    self.assertTrue(self.__check_colortemp_success(val))

    # high color temp check
    val = high_temp
    self.assertTrue(self.__check_colortemp_success(val))

    # greater than high color temp check
    val = high_temp + 1
    self.assertTrue(self.__check_colortemp_failure(val))

  def __get_colorxy_cmd(self, x, y):
    return test_context.weave_cmd_arg_constructor(
        'colorXy', 'colorSetting',
        '{\"colorX": ' + str(x) + ', \"colorY\": ' + str(y) + '}')

  def __check_colorxy_success(self, x, y):
    cmd = self.__get_colorxy_cmd(x, y)
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] ColorXy.*100:',
              r'\[.*\] ColorMode: colorXy'])

  def __check_colorxy_success_outside_rgb(self, x, y, expected_x, expected_y):
    cmd = self.__get_colorxy_cmd(x, y)
    # pylint: disable=anomalous-backslash-in-string
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] ColorXy.*100:.* not within RGB triangle',
              r'\[.*\] ColorXy.*100: \(' + expected_x + ',' + expected_y + '\)',
              r'\[.*\] ColorMode: colorXy'])

  def test_light_colorxy(self):
    low_val = 0.0
    high_val = 1.0

    # check low_val outside rgb
    x = low_val
    y = low_val
    expected_x = '[0-2][0-9]'
    expected_y = '[0-9]'
    self.assertTrue(self.__check_colorxy_success_outside_rgb(x, y,
                                                             expected_x,
                                                             expected_y))

    # check high_val outside rgb
    x = high_val
    y = high_val
    expected_x = '[5-7][0-9]'
    expected_y = '[3-5][0-9]'
    self.assertTrue(self.__check_colorxy_success_outside_rgb(x, y,
                                                             expected_x,
                                                             expected_y))

    # check random value within rgb
    x = 0.35
    y = 0.42
    self.assertTrue(self.__check_colorxy_success(x, y))

  def tearDown(self):
    self.tctxt.test_teardown()

if __name__ == '__main__':
  unittest.main()
