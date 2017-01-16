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

"""Local on/off test."""

from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import test_context
from autotest_lib.utils.test_context import TestContext


# pylint: disable=invalid-name
class local_onoff(test.test):
  """Runs the local on off test on device."""
  version = 1

  def run_once(self, test_delay=0, test_cnt=0, host=None):
    """Exercise the local onoff test on an iota device.

    Args:
      test_delay: Delay between commands.
      test_cnt: Number of test iterations.
      host: host object representing the device under test.
    """
    if host is None:
      raise error.TestFail('local on/off test executed without a host')
    self.host = host

    on_cmd = test_context.ON_CLI_COMMAND
    off_cmd = test_context.OFF_CLI_COMMAND

    tctxt = TestContext(arg_dict=self.host.test_args)
    tctxt.connect_to_wifi()
    tctxt.register()
    out_file = self.job.resultdir + '/out.log'

    for i in range(test_cnt):
      print 'Test iteration: %d' % i

      if tctxt.device_send_and_expect(on_cmd, ['']) is False:
        raise error.TestFail('on command failed in device side')
      if tctxt.verify_powerswitch_server_changes(test_delay, out_file,
                                                 True) is False:
        raise error.TestFail('On command test failed in server side')

      if tctxt.device_send_and_expect(off_cmd, ['']) is False:
        raise error.TestFail('off command failed in device side')
      if tctxt.verify_powerswitch_server_changes(test_delay, out_file,
                                                 False) is False:
        raise error.TestFail('On command test failed in server side')
