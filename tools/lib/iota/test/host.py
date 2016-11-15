#!/usr/bin/python
#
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

"""Host device specific code."""

import os
import subprocess
from device import Device
import pexpect.fdpexpect
import test_context

LIGHT_BINARY = '/out/host/examples/light/light'
BUILD_LIGHT = ['make', '-C', 'examples/host/light', '-j']
CLEAN_COMMAND = ['make', '-j', 'clean']


class Host(Device):
  """Host device specific code."""

  def __init__(self, sdk_root):
    Device.__init__(self, 'host', 'Linux')
    self.sdk_dir = sdk_root
    if not self.sdk_dir:
      raise IOError('sdk_root not defined')
    self.sdk_dir = os.path.expanduser(self.sdk_dir)
    if not os.path.isdir(self.sdk_dir):
      raise IOError(self.sdk_dir + ' is not a valid directory')

  def build(self):
    print 'Host build start'
    sdk_dir = self.sdk_dir
    subprocess.check_call(CLEAN_COMMAND, cwd=sdk_dir)
    subprocess.check_call(BUILD_LIGHT, cwd=sdk_dir)
    print 'Host build done'

  def flash(self):
    print 'No flashing required for host device'

  def wait_for_shell(self):
    return test_context.send_and_expect(self.device_fd, '\r\r', '> ')

  def connect(self, log_file, instance_name):
    # Open a connection to the host
    print 'Connecting to host'
    cmd = self.sdk_dir + LIGHT_BINARY
    if instance_name:
      cmd = ' '.join([cmd, '-n', instance_name])

    self.device_fd = pexpect.spawn(cmd)
    if self.device_fd is None:
      raise IOError('Failed to create pexpect object')
    self.device_fd.logfile = file(log_file, 'w')

