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

"""Iota Light device traits test."""

import time
from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import device_traits
from autotest_lib.utils import light_traits
from autotest_lib.utils.test_context import TestContext


# pylint: disable=invalid-name
class light_device_traits(test.test):
  """Runs the light device traits integration test."""
  version = 1

  def run_once(self, test_delay=0, test_cnt=0, fail_thresh=0, host=None):
    """Exercise the light example schema on an iota device.

    Args:
      test_delay: Delay between each command
      test_cnt: Number of times the test should be executed.
      fail_thresh: Failure Threshold for test.
      host: host object representing the device under test.
    """
    if host is None:
      raise error.TestFail('light device traits test executed without a host')
    self.host = host

    tctxt = TestContext(arg_dict=self.host.test_args)
    fail_thresh_dict = {}
    sub_tests = ['name', 'description', 'location', 'on', 'off', 'brightness',
                 'colortemp', 'colorxy']
    for sub_test in sub_tests:
      fail_thresh_dict[sub_test] = fail_thresh
    tctxt.register_failure_threshold(fail_thresh_dict, test_cnt, False, error)

    tctxt.connect_to_wifi()
    if tctxt.register() is None:
      raise error.TestFail('Cannot proceed test with registration failure')

    for i in range(test_cnt):
      print 'Test iteration: %d' % i

      # device tests
      if device_traits.check_name_success(tctxt, 'autotest name') is False:
        tctxt.fail_handle('name', 'set name test failed.')

      if device_traits.check_description_success(
          tctxt, 'autotest desc') is False:
        tctxt.fail_handle('description', 'set description test failed.')

      if device_traits.check_location_success(
          tctxt, 'autotest loc') is False:
        tctxt.fail_handle('location', 'set location test failed.')

      # light tests
      if light_traits.test_light_on(tctxt) is False:
        tctxt.fail_handle('on', 'light on test failed.')

      if light_traits.test_light_off(tctxt) is False:
        tctxt.fail_handle('off', 'light off test failed.')

      if light_traits.check_brightness_success(tctxt, 0.4) is False:
        tctxt.fail_handle('brightness', 'brightness test failed.')

      if light_traits.check_colortemp_success(tctxt, 300) is False:
        tctxt.fail_handle('colortemp', 'color temp test failed.')

      if light_traits.check_colorxy_success(tctxt, 0.35, 0.42) is False:
        tctxt.fail_handle('colorxy', 'color xy test failed.')

      time.sleep(test_delay)

    tctxt.print_and_check_test_results()
