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

"""Long running test."""

import threading
import time
from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import test_context
from autotest_lib.utils.test_context import TestContext


class TestStatus(object):
  TEST_IN_PROGRESS, TEST_SUCCESS, TEST_FAILED = range(3)

TEST_STATUS = TestStatus.TEST_IN_PROGRESS


# pylint: disable=invalid-name
class long_running_test(test.test):
  """Runs the long running test on device."""
  version = 1

  def run_once(self, test_duration=0, test_delay=0, host=None):
    """Exercise the long running test on an iota device.

    Args:
      test_duration: Max duration for the test to complete.
      test_delay: Delay between commands.
      host: host object representing the device under test.
    """
    global TEST_STATUS

    # Number of seconds to delay weave_client output.
    weave_client_delay = 5

    self.host = host
    tctxt = TestContext(arg_dict=self.host.test_args)
    tctxt.connect_to_wifi()
    tctxt.register()

    log_file = self.job.resultdir + '/long_running_test.log'
    out_file = self.job.resultdir + '/out.log'
    end_time = time.time() + test_duration

    condition = threading.Condition()
    condition.acquire()
    t = threading.Thread(target=check_device_online,
                         args=(tctxt, log_file, end_time, condition,))
    t.start()
    power_switch_state = False
    error_msg = 'Device went offline'

    while TEST_STATUS is TestStatus.TEST_IN_PROGRESS:
      # Generic powerswitch on off test
      cmd = test_context.weave_cmd_arg_constructor(
          'onOff', 'state', 'on' if power_switch_state else 'off')

      if tctxt.weave_client_send_and_expect(cmd, ['']) is False:
        TEST_STATUS = TestStatus.TEST_FAILED
        error_msg = 'Turning %s test failed' % (
            'on' if power_switch_state else 'off')
        break

      if tctxt.verify_powerswitch_server_changes(
          weave_client_delay, out_file, power_switch_state) is False:
        TEST_STATUS = TestStatus.TEST_FAILED
        error_msg = '%s command test failed in server side' % (
            'On' if power_switch_state else 'Off')
        break

      power_switch_state = not power_switch_state
      condition.wait(test_delay)

    condition.release()
    t.join()

    if TEST_STATUS is TestStatus.TEST_FAILED:
      raise error.TestFail(error_msg)


def check_device_online(tctxt, log_file, end_time, condition):
  """Method to check device online status."""

  global TEST_STATUS

  # Arbitrary time to delay weave_client call
  weave_client_delay = 1
  # Arbitrary sleep time to periodically check device status.
  device_check_nap_time = 30
  while time.time() < end_time and TEST_STATUS is TestStatus.TEST_IN_PROGRESS:
    condition.acquire()
    if tctxt.verify_connection_status_online(weave_client_delay,
                                             log_file) is False:
      TEST_STATUS = TestStatus.TEST_FAILED
      condition.notify_all()
      condition.release()
      return
    else:
      condition.release()

    time.sleep(device_check_nap_time)

  if TEST_STATUS is TestStatus.TEST_IN_PROGRESS:
    TEST_STATUS = TestStatus.TEST_SUCCESS
