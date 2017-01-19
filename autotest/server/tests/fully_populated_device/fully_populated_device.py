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

"""Fully populated device test."""

import random
import string
import time

from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import device_traits
from autotest_lib.utils.test_context import TestContext


# pylint: disable=invalid-name
class fully_populated_device(test.test):
  """Runs the fully populdated device test on iota device."""
  version = 1

  def run_once(self, test_delay=0, test_cnt=0, fail_thresh=0, host=None):
    """Exercise the fully populated device test on an iota device.

    Args:
      test_delay: Delay between commands.
      test_cnt: Number of test iterations.
      fail_thresh: Failure Threshold for test.
      host: host object representing the device under test.
    """
    if host is None:
      raise error.TestFail('fully populated device test executed without host')
    self.host = host

    tctxt = TestContext(arg_dict=self.host.test_args)
    fail_thresh_dict = {}
    sub_tests = ['name', 'name255', 'name256', 'location', 'location255',
                 'location256', 'description', 'description255',
                 'description256']
    for sub_test in sub_tests:
      fail_thresh_dict[sub_test] = fail_thresh
    tctxt.register_failure_threshold(fail_thresh_dict, test_cnt, False, error)
    tctxt.connect_to_wifi()
    if tctxt.register() is None:
      raise error.TestFail('Cannot proceed without successful registration')

    for i in range(test_cnt):
      print 'Test iteration: %d' % i

      # normal name
      name = 'mygoogdevice'
      if device_traits.check_name_success(tctxt, name) is False:
        tctxt.fail_handle('name', 'Set normal name failed.')

      # name length 255
      name = ''.join(random.choice(string.lowercase) for x in range(255))
      if device_traits.check_name_success(tctxt, name) is False:
        tctxt.fail_handle('name255', 'Set name of length 255 failed.')

      # name length 256
      name = ''.join(random.choice(string.lowercase) for x in range(256))
      if device_traits.check_length_failure(
          tctxt, device_traits.get_name_cmd(name)) is False:
        tctxt.fail_handle('name256', 'Set name of length 256 failed.')

      # normal location
      location = 'mtv'
      if device_traits.check_location_success(tctxt, location) is False:
        tctxt.fail_handle('location', 'Set normal location failed.')

      # location length 255
      location = ''.join(random.choice(string.lowercase) for x in range(255))
      if device_traits.check_location_success(tctxt, location) is False:
        tctxt.fail_handle('location255', 'Set location of length 255 failed.')

      # location length 256
      location = ''.join(random.choice(string.lowercase) for x in range(256))
      if device_traits.check_length_failure(
          tctxt, device_traits.get_location_cmd(location)) is False:
        tctxt.fail_handle('location256', 'Set location of length 256 failed.')

      # normal description
      description = 'this is my device'
      if device_traits.check_description_success(tctxt, description) is False:
        tctxt.fail_handle('description', 'Set normal description failed.')

      # description length 255
      description = ''.join(random.choice(string.lowercase) for x in range(255))
      if device_traits.check_description_success(tctxt, description) is False:
        tctxt.fail_handle('description255',
                          'Set description of length 255 failed.')

      # description length 256
      description = ''.join(random.choice(string.lowercase) for x in range(256))
      if device_traits.check_length_failure(
          tctxt, device_traits.get_description_cmd(description)) is False:
        tctxt.fail_handle('description256',
                          'Set description of length 256 failed.')

      time.sleep(test_delay)

    tctxt.print_and_check_test_results()
