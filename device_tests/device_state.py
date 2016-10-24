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

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
import test_context
from test_context import TestContext
import unittest


class TestDeviceMethods(unittest.TestCase):
  """Tests for device configuration."""

  @classmethod
  def setUpClass(cls):
    with open('/tmp/devicestate.conf', 'r') as myfile:
      data = myfile.read().replace('\n', '')
      args = data.split(' ')
    cls.tctxt = TestContext(args)
    cls.tctxt.connect_to_wifi()
    cls.device_id = cls.tctxt.register()

  def setUp(self):
    self.tctxt = TestDeviceMethods.tctxt
    self.assertTrue(self.tctxt and self.tctxt.test_setup())

  def test_name_set(self):
    name = 'mygoogdevice'
    cmd = test_context.weave_cmd_arg_constructor('device', 'name', name)
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Updating Device State', name]))

  def test_namelen255_set(self):
    name = ''.join(random.choice(string.lowercase) for x in range(255))
    cmd = test_context.weave_cmd_arg_constructor('device', 'name', name)
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Updating Device State', name]))

  def test_location_set(self):
    location = 'mtv'
    cmd = test_context.weave_cmd_arg_constructor('device', 'location', location)
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Updating Device State', location]))

  def test_locationlen255_set(self):
    location = ''.join(random.choice(string.lowercase) for x in range(255))
    cmd = test_context.weave_cmd_arg_constructor('device', 'location', location)
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Updating Device State', location]))

  def test_description_set(self):
    description = 'this is my device'
    cmd = test_context.weave_cmd_arg_constructor('device',
                                                 'description', description)
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Updating Device State', description]))

  def test_descriptionlen255_set(self):
    description = ''.join(random.choice(string.lowercase) for x in range(255))
    cmd = test_context.weave_cmd_arg_constructor('device',
                                                 'description', description)
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Updating Device State', description]))

  def tearDown(self):
    self.tctxt.test_teardown()

if __name__ == '__main__':
  unittest.main()
