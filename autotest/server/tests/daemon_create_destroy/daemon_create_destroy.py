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

"""Daemon create and destroy test."""

import time

from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import test_context
from autotest_lib.utils.test_context import TestContext


# pylint: disable=invalid-name
class daemon_create_destroy(test.test):
  """Runs the daemon create and destroy test on device."""
  version = 1

  def run_once(self, test_delay=0, test_cnt=0, host=None):
    """Exercise the daemon create and destroy test on an iota device.

    Args:
      test_delay: Delay between commands.
      test_cnt: Number of test iterations.
      host: host object representing the device under test.
    """
    if host is None:
      raise error.TestFail('daemon create destroy test executed without a host')
    self.host = host

    tctxt = TestContext(arg_dict=self.host.test_args)
    tctxt.connect_to_wifi()
    if tctxt.register() is None:
      raise error.TestFail('Cannot proceed without successful registration')

    create_cmd = test_context.IOTA_DAEMON_CREATE_CLI_CMD
    destroy_cmd = test_context.IOTA_DAEMON_DESTROY_CLI_CMD

    for i in range(test_cnt):
      print 'Test iteration: %d' % i

      if tctxt.device_send_and_expect(
          destroy_cmd, ['Daemon thread terminated']) is False:
        raise error.TestFail('daemon destroy cmd failed')

      if tctxt.device_send_and_expect(
          create_cmd, ['Iota Daemon created', 'Connecting to GCM']) is False:
        raise error.TestFail('daemon create failed')

      time.sleep(test_delay)
