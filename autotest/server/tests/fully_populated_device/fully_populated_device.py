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

  def run_once(self, test_delay=0, test_cnt=0, host=None):
    """Exercise the fully populated device test on an iota device.

    Args:
      test_delay: Delay between commands.
      test_cnt: Number of test iterations.
      host: host object representing the device under test.
    """
    if host is None:
      raise error.TestFail('fully populated device test executed without host')
    self.host = host

    tctxt = TestContext(arg_dict=self.host.test_args)
    tctxt.connect_to_wifi()
    tctxt.register()

    for i in range(test_cnt):
      print 'Test iteration: %d' % i

      # normal name
      name = 'mygoogdevice'
      if device_traits.check_name_success(tctxt, name) is False:
        raise error.TestFail('Set normal name failed.')

      # name length 255
      name = ''.join(random.choice(string.lowercase) for x in range(255))
      if device_traits.check_name_success(tctxt, name) is False:
        raise error.TestFail('Set name of length 255 failed.')

      # name length 256
      name = ''.join(random.choice(string.lowercase) for x in range(256))
      if device_traits.check_length_failure(
          tctxt, device_traits.get_name_cmd(name)) is False:
        raise error.TestFail('Set name of length 256 failed.')

      # normal location
      location = 'mtv'
      if device_traits.check_location_success(tctxt, location) is False:
        raise error.TestFail('Set normal location failed.')

      # location length 255
      location = ''.join(random.choice(string.lowercase) for x in range(255))
      if device_traits.check_location_success(tctxt, location) is False:
        raise error.TestFail('Set location of length 255 failed.')

      # location length 256
      location = ''.join(random.choice(string.lowercase) for x in range(256))
      if device_traits.check_length_failure(
          tctxt, device_traits.get_location_cmd(location)) is False:
        raise error.TestFail('Set location of length 256 failed.')

      # normal description
      description = 'this is my device'
      if device_traits.check_description_success(tctxt, description) is False:
        raise error.TestFail('Set normal description failed.')

      # description length 255
      description = ''.join(random.choice(string.lowercase) for x in range(255))
      if device_traits.check_description_success(tctxt, description) is False:
        raise error.TestFail('Set description of length 255 failed.')

      # description length 256
      description = ''.join(random.choice(string.lowercase) for x in range(256))
      if device_traits.check_length_failure(
          tctxt, device_traits.get_description_cmd(description)) is False:
        raise error.TestFail('Set description of length 256 failed.')

      time.sleep(test_delay)
