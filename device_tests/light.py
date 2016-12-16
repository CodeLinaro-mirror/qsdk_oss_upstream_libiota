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

import light_traits

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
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
    self.assertTrue(light_traits.test_light_on(self.tctxt))

  def test_light_off(self):
    self.assertTrue(light_traits.test_light_off(self.tctxt))

  def test_light_brightness(self):
    low_brightness = 0.0
    high_brightness = 1.0

    # low value check
    val = low_brightness + 0.01
    self.assertTrue(light_traits.check_brightness_success(self.tctxt, val))

    # high value check
    val = high_brightness
    self.assertTrue(light_traits.check_brightness_success(self.tctxt, val))

    # mid value check
    val = 0.5
    self.assertTrue(light_traits.check_brightness_success(self.tctxt, val))

    # set brightness to 0 and check light off
    val = 0
    self.assertTrue(light_traits.check_brightness_lightoff(self.tctxt, val))

    # set brightness to > 0 and check light on
    val = 0.3
    self.assertTrue(light_traits.check_brightness_lighton(self.tctxt, val))

  def test_light_colortemp(self):
    low_temp = 153
    high_temp = 500

    # lowest color temp check
    val = low_temp
    self.assertTrue(light_traits.check_colortemp_success(self.tctxt, val))

    # less than lowest color temp check
    val = low_temp - 1
    self.assertTrue(light_traits.check_colortemp_failure(self.tctxt, val))

    # mid value
    val = low_temp + (high_temp - low_temp) / 2
    self.assertTrue(light_traits.check_colortemp_success(self.tctxt, val))

    # high color temp check
    val = high_temp
    self.assertTrue(light_traits.check_colortemp_success(self.tctxt, val))

    # greater than high color temp check
    val = high_temp + 1
    self.assertTrue(light_traits.check_colortemp_failure(self.tctxt, val))

  def test_light_colorxy(self):
    low_val = 0.0
    high_val = 1.0

    # check low_val outside rgb
    x = low_val
    y = low_val
    expected_x = '[0-2][0-9]'
    expected_y = '[0-9]'
    self.assertTrue(light_traits.check_colorxy_success_outside_rgb(self.tctxt,
                                                                   x, y,
                                                                   expected_x,
                                                                   expected_y))

    # check high_val outside rgb
    x = high_val
    y = high_val
    expected_x = '[5-7][0-9]'
    expected_y = '[3-5][0-9]'
    self.assertTrue(light_traits.check_colorxy_success_outside_rgb(self.tctxt,
                                                                   x, y,
                                                                   expected_x,
                                                                   expected_y))

    # check random value within rgb
    x = 0.35
    y = 0.42
    self.assertTrue(light_traits.check_colorxy_success(self.tctxt, x, y))

  def tearDown(self):
    self.tctxt.test_teardown()

if __name__ == '__main__':
  unittest.main()
