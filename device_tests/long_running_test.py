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

"""Long running test based on UnitTest."""

import itertools
import os
import sys
import time
import unittest

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
import test_context
from test_context import TestContext


class TestLongRunMethods(unittest.TestCase):

  def test_10min_inf_lighton_host(self):
    tctxt = TestContext(arg_dict={
        'device_type': 'host',
        'binary_path': IOTA_ROOT + '/out/host/examples/light/light'
        })
    tctxt.connect_to_wifi()
    tctxt.register()

    for i in itertools.count():
      print 'iter: #' + str(i)
      cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'on', 'powerSwitch')
      if tctxt.weave_client_send_and_expect(
          cmd, [r'\[.*\] turning light on']) is False:
        print 'Light on test failed.'
      time.sleep(600)

