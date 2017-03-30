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
from interactive import InteractiveCommand

SHELL_PROMPT = '> '


class Host(Device):
  """Host device specific code."""

  @classmethod
  def init_args(cls, platform_parser):
    parser = platform_parser.add_parser('host', help='Host platform args.')
    parser.add_argument(
        '--sdk_root', help='Directory holding the libiota source', type=str)

  def __init__(self, args):
    Device.__init__(self, 'host', 'Linux')
    self.args = args
    self.shell_prompt = SHELL_PROMPT

  def build(self, iota_device, build_flags):
    print 'Host build start'
    if not self.args.sdk_root:
      raise IOError('sdk_root not defined')
    self.args.sdk_root = os.path.expanduser(self.args.sdk_root)
    if not os.path.isdir(self.args.sdk_root):
      raise IOError(self.args.sdk_root + ' is not a valid directory')
    sdk_dir = self.args.sdk_root
    clean_command = ['make', '-C', 'examples/host/' + iota_device,
                     '-j', 'clean']
    subprocess.check_call(clean_command, cwd=sdk_dir)
    build_command = ['make', '-C', 'examples/host/' + iota_device, '-j',
                     build_flags]
    subprocess.check_call(build_command, cwd=sdk_dir)
    print 'Host build done'

  def flash(self, iota_device):
    print 'No flashing required for host device'

  def device_delete(self):
    if self.instance_name is None:
      print 'Cannot delete device without instance name'
      return
    device_filename = os.path.expanduser('~/.iota/' + self.instance_name +
                                         '/goog_device')
    if os.path.exists(device_filename):
      os.remove(device_filename)

  def platform_connect(self,
                       log_file,
                       stat_obj,
                       event_logger,
                       binary_path=None,
                       instance_name=None):
    # Open a connection to the host
    print 'Connecting to host'
    if binary_path is None:
      raise IOError('binary path is not defined')
    if os.path.isfile(binary_path) is False:
      raise IOError('%s doesn\'t exist' % binary_path)

    # Cache binary path and instance name to the host object
    self.binary_path = binary_path
    self.instance_name = instance_name
    self.log_file = log_file
    self.stat_obj = stat_obj
    self.event_logger = event_logger

    cmd = binary_path
    if instance_name:
      cmd = ' '.join([cmd, '-n', instance_name])

    self.device_fd = InteractiveCommand(os.path.basename(binary_path),
                                        cmd,
                                        stat_obj,
                                        event_logger,
                                        logfile=file(log_file, 'a'))
    if self.device_fd is None:
      raise IOError('Failed to spawn interactive command')

  def platform_reset(self):
    self.device_fd.sendcontrol('c')
    self.device_fd.expect_eof()
    self.connect(self.log_file,
                 self.stat_obj,
                 self.event_logger,
                 self.binary_path,
                 self.instance_name)
