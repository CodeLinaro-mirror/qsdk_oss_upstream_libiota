# Copyright 2017 Google Inc. All rights reserved.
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

"""Tests for television device."""
from iota_device import IotaDevice
import test_context


class Television(IotaDevice):
  """TestCase class for television device."""

  def __init__(self, tctxt):
    self.tctxt = tctxt

  def server_sanity_test(self):
    return self.test_television_volume()

  def local_sanity_test(self, out_file):
    print 'Basic local television test not implemented'
    return True

  def test_television_on(self):
    cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'on')
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] turning television on'])

  def test_television_off(self):
    cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'off')
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] turning television off'])

  def test_television_mute_on(self):
    cmd = test_context.weave_cmd_arg_constructor('volumeSetting',
                                                 'muted',
                                                 'true')
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] setting mute on'])

  def test_television_mute_off(self):
    cmd = test_context.weave_cmd_arg_constructor('volumeSetting',
                                                 'muted',
                                                 'false')
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] setting mute off'])

  def test_television_volume(self, volume=10):
    cmd = test_context.weave_cmd_arg_constructor('volumeSetting',
                                                 'volume',
                                                 str(volume))
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] setting television volume to ' + str(volume)])

  def test_television_video_input(self, current_input=2):
    cmd = test_context.weave_cmd_arg_constructor('videoInputs',
                                                 'currentInput',
                                                 str(current_input))
    return self.tctxt.weave_client_send_and_expect(
        cmd, [r'\[.*\] setting current input to ' + str(current_input)])
