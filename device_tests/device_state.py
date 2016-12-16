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

"""UnitTests for device configuration."""

import os
import random
import string
import sys
import unittest

import device_traits

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
from test_context import TestContext


class TestDeviceMethods(unittest.TestCase):
  """Tests for device configuration."""

  @classmethod
  def setUpClass(cls):
    with open('/tmp/device_state.conf', 'r') as myfile:
      data = myfile.read().replace('\n', '')
      args = data.split(' ')
    cls.tctxt = TestContext(args)
    cls.tctxt.connect_to_wifi()
    cls.device_id = cls.tctxt.register()

  def setUp(self):
    self.tctxt = TestDeviceMethods.tctxt
    self.assertTrue(self.tctxt and self.tctxt.test_setup())

  def test_name_set(self):
    # normal name
    name = 'mygoogdevice'
    self.assertTrue(device_traits.check_name_success(self.tctxt, name))

    # name length 255
    name = ''.join(random.choice(string.lowercase) for x in range(255))
    self.assertTrue(device_traits.check_name_success(self.tctxt, name))

    # name length 256
    name = ''.join(random.choice(string.lowercase) for x in range(256))
    self.assertTrue(device_traits.check_length_failure(
        self.tctxt, device_traits.get_name_cmd(name)))

  def test_location_set(self):
    # normal location
    location = 'mtv'
    self.assertTrue(device_traits.check_location_success(self.tctxt, location))

    # location length 255
    location = ''.join(random.choice(string.lowercase) for x in range(255))
    self.assertTrue(device_traits.check_location_success(self.tctxt, location))

    # location length 256
    location = ''.join(random.choice(string.lowercase) for x in range(256))
    self.assertTrue(device_traits.check_length_failure(
        self.tctxt, device_traits.get_location_cmd(location)))

  def test_description_set(self):
    # normal description
    description = 'this is my device'
    self.assertTrue(device_traits.check_description_success(self.tctxt,
                                                            description))

    # description length 255
    description = ''.join(random.choice(string.lowercase) for x in range(255))
    self.assertTrue(device_traits.check_description_success(
        self.tctxt, description))

    # description length 256
    description = ''.join(random.choice(string.lowercase) for x in range(256))
    self.assertTrue(device_traits.check_length_failure(
        self.tctxt, device_traits.get_description_cmd(description)))

  def tearDown(self):
    self.tctxt.test_teardown()

if __name__ == '__main__':
  unittest.main()
