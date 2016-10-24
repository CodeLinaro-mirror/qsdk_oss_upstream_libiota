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

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
import test_context
from test_context import TestContext
import unittest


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

  def test_light_brightness(self):
    cmd = test_context.weave_cmd_arg_constructor('brightness', 'brightness',
                                                 '0.88')
    self.assertTrue(self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] Bright']))

  def tearDown(self):
    self.tctxt.test_teardown()

if __name__ == '__main__':
  unittest.main()
