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

import logging
import threading
import time
from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import test_context
from autotest_lib.utils.test_context import TestContext


class TestStatus(object):
  TEST_IN_PROGRESS, TEST_SUCCESS, TEST_FAILED = range(3)

TEST_STATUS = TestStatus.TEST_IN_PROGRESS
DEVICE_ONLINE = True

# Number of seconds to delay weave_client output.
WEAVE_CLIENT_DELAY = 5

# Max times the command check can fail when device is online.
CMD_CHECK_RETRIES = 2

# Arbitrary sleep time to periodically check device status.
DEVICE_CHECK_NAP_TIME = 30

# Max time we tolerate broken connection when device is online.
# Should be > than DEVICE_CHECK_NAP_TIME and GCM_conn_tmout
CONN_BROKEN_TIMEOUT = 100


# pylint: disable=invalid-name
class long_running_test(test.test):
  """Runs the long running test on device."""
  version = 1

  def run_once(self, test_duration=0, test_delay=0, strict='True',
               tolerance_time=0, device_id=None, reset_test='True',
               wifi_connect='True', host=None):
    """Exercise the long running test on an iota device.

    Args:
      test_duration: Max duration for the test to complete.
      test_delay: Delay between commands.
      strict: if strict mode is False, test doesn't stop if device is offline.
      tolerance_time: Max time the device can stay offline in order for the test
                      to still pass.
      device_id: Pass device id of the device. This will prevent test from
                 registering the device and assumes that the device id passed
                 is right.
      reset_test: This controls if the device has to reset during test context
                  initialization. Default behavior is to reset.
      wifi_connect: This controls if the device has to connect to wifi. Default
                    behavior is to connect.
      host: host object representing the device under test.
    """
    global TEST_STATUS

    if tolerance_time < DEVICE_CHECK_NAP_TIME:
      raise error.TestFail('You cannot set tolerance time(%d) lower than %d' %
                           (tolerance_time, DEVICE_CHECK_NAP_TIME))

    strict = (strict == 'True')
    self.host = host
    self.host.test_args['reset_test'] = (reset_test == 'True')
    tctxt = TestContext(arg_dict=self.host.test_args)

    if wifi_connect == 'True':
      tctxt.connect_to_wifi()

    if device_id:
      tctxt.register_complete(device_id)
    elif tctxt.register() is None:
      raise error.TestFail('Cannot proceed without successful registration')

    log_file = self.job.resultdir + '/long_running_test.log'
    out_file = self.job.resultdir + '/out.log'
    end_time = time.time() + test_duration

    condition = threading.Condition()
    condition.acquire()
    t = threading.Thread(target=check_device_online,
                         args=(tctxt, log_file, end_time, condition,
                               tolerance_time, strict,))
    t.start()
    power_switch_state = False
    error_msg = 'Device went offline'

    while TEST_STATUS is TestStatus.TEST_IN_PROGRESS:
      # Generic powerswitch on off test
      cmd = test_context.weave_cmd_arg_constructor(
          'onOff', 'state', 'on' if power_switch_state else 'off')

      if not tctxt.weave_client_send_and_expect(cmd, ['']):
        TEST_STATUS = TestStatus.TEST_FAILED
        error_msg = 'Turning %s test failed' % (
            'on' if power_switch_state else 'off')
        break

      cmd_passed = True
      for _ in range(CMD_CHECK_RETRIES):
        if not DEVICE_ONLINE:
          # We let the device online thread to set test failure if required
          cmd_passed = True
          break
        # Command could still fail when device is online because:
        # 1) Device just went offline and is not detected by our thread yet.
        # 2) GCM connection is broken and the device has not retried connection
        # yet.
        # So try CMD_CHECK_RETRIES times
        if tctxt.verify_powerswitch_server_changes(
            WEAVE_CLIENT_DELAY, out_file, power_switch_state):
          cmd_passed = True
          break
        else:
          cmd_passed = False
          condition.wait(CONN_BROKEN_TIMEOUT)

      if not cmd_passed:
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


def check_device_online(tctxt, log_file, end_time, condition,
                        tolerance_time, strict):
  """Method to check device online status."""

  global TEST_STATUS
  global DEVICE_ONLINE

  offline_time = 0
  while time.time() < end_time and TEST_STATUS is TestStatus.TEST_IN_PROGRESS:
    condition.acquire()
    if not tctxt.verify_connection_status_online(WEAVE_CLIENT_DELAY, log_file):
      logging.info('Device found offline')
      DEVICE_ONLINE = False
      offline_time += DEVICE_CHECK_NAP_TIME
      if strict and offline_time >= tolerance_time:
        TEST_STATUS = TestStatus.TEST_FAILED
        condition.notify_all()
        condition.release()
        break
      else:
        condition.release()
    else:
      condition.release()
      DEVICE_ONLINE = True
      offline_time = 0

    time.sleep(DEVICE_CHECK_NAP_TIME)

  if TEST_STATUS is TestStatus.TEST_IN_PROGRESS:
    TEST_STATUS = TestStatus.TEST_SUCCESS
