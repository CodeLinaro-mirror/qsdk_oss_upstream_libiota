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

"""Load test."""

import time
from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import test_context
from autotest_lib.utils.test_context import TestContext
import pexpect.fdpexpect

# Arbitrary sleep time to check test complete.
TEST_COMPLETE_NAP_TIME = 5


# pylint: disable=invalid-name
class load_test(test.test):
  """Runs the load test on device."""
  version = 1

  def run_once(self, test_delay=0, test_cnt=0, test_mode=None, host=None):
    """Exercise the long running test on an iota device.

    Args:
      test_delay: Delay between commands.
      test_cnt: Number of test iterations.
      test_mode: Mode determines the type of test. Eg., server, local.
      host: host object representing the device under test.
    """
    if host is None:
      raise error.TestFail('load test executed without a host')
    self.host = host

    if test_mode is None:
      raise error.TestFail('load test executed without passing test_mode')

    tctxt = TestContext(arg_dict=self.host.test_args)
    tctxt.connect_to_wifi()
    device_id = tctxt.register()
    if device_id is None:
      raise error.TestFail('Cannot proceed without successful registration')

    power_switch_state = True
    on_cmd = test_context.ON_CLI_COMMAND
    off_cmd = test_context.OFF_CLI_COMMAND

    for i in range(test_cnt):
      print 'Test iteration: %d' % i
      # Flip state for each iteration
      power_switch_state = not power_switch_state
      if test_mode is 'server':
        cmd = test_context.weave_cmd_arg_constructor(
            'onOff', 'state', 'on' if power_switch_state else 'off', 'powerSwitch')
        tctxt.weave_client_send_and_expect(cmd, [pexpect.EOF],
                                           tmout=test_delay)
      elif test_mode is 'local':
        tctxt.device_send_and_expect(on_cmd if power_switch_state else off_cmd,
                                     [pexpect.EOF], tmout=test_delay)

    max_wait_time_for_one_command = 3  # in seconds
    max_wait_time_after_test = (test_cnt * max_wait_time_for_one_command)
    end_time = time.time() + max_wait_time_after_test

    # Wait for test to complete
    if test_mode is 'local':
      wait_for_local_test_to_complete(tctxt, end_time)
    elif test_mode is 'server':
      cmd_out_file = self.job.resultdir + '/cmd_out.log'
      wait_for_server_test_to_complete(tctxt, device_id, cmd_out_file, end_time)

    # Check if device is still responsive by sending one command
    power_switch_state = not power_switch_state
    cmd = tctxt.build_weave_client_cmd(
        test_context.weave_cmd_arg_constructor(
            'onOff', 'state', 'on' if power_switch_state else 'off', 'powerSwitch'))
    final_cmd_log = self.job.resultdir + '/final_cmd.log'
    weave_client_output = pexpect.spawn(' '.join(cmd),
                                        logfile=file(final_cmd_log, 'a'))
    try:
      weave_client_output.expect(r'ID: \x1b\[0m([0-9a-f-]+)\r\n')
    except:
      raise error.TestFail('Failed to get command ID')
    cmd_id = ''
    if weave_client_output.match:
      cmd_id = weave_client_output.match.group(1)
    else:
      raise error.TestFail('Failed to extract command ID')
    print 'Final cmd id: ' + cmd_id

    # Number of seconds to wait for command to be done.
    weave_client_cmd_tmout = 20
    time.sleep(weave_client_cmd_tmout)

    # Check if command is done
    cmd = ' '.join([tctxt.get_weave_client(), 'command', '-s', '-c', cmd_id,
                    '-d', device_id])
    weave_client_output = pexpect.spawn(cmd,
                                        logfile=file(final_cmd_log, 'a'))
    try:
      weave_client_output.expect(r'State: \x1b\[0mdone\r\n')
    except:
      raise error.TestFail('Final command is not done')

    weave_out_file = self.job.resultdir + '/weave_out.log'
    # Number of seconds to delay before getting weave_client output.
    # The delay is mostly to flush serial out
    weave_client_delay = 2
    if tctxt.verify_powerswitch_server_changes(
        weave_client_delay, weave_out_file, power_switch_state) is False:
      raise error.TestFail('%s command test failed in server side' % (
          'On' if power_switch_state else 'Off'))


def wait_for_local_test_to_complete(tctxt, end_time):
  wait_for_test_complete = True
  while wait_for_test_complete and time.time() < end_time:
    if tctxt.device_send_and_expect('\r', 'Updating Device State') is False:
      wait_for_test_complete = False
    else:
      time.sleep(TEST_COMPLETE_NAP_TIME)


def wait_for_server_test_to_complete(tctxt, device_id, cmd_out_file, end_time):
  cmd = ' '.join([tctxt.get_weave_client(), 'command', '-l', '-d', device_id])
  wait_for_test_complete = True
  while wait_for_test_complete and time.time() < end_time:
    weave_client_output = pexpect.spawn(cmd, logfile=file(cmd_out_file, 'a'))
    try:
      weave_client_output.expect('queued', timeout=10)
      time.sleep(TEST_COMPLETE_NAP_TIME)
    except pexpect.EOF:
      wait_for_test_complete = False
