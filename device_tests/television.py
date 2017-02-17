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


class Television(IotaDevice):
  """TestCase class for television device."""

  def __init__(self, tctxt):
    self.tctxt = tctxt

  def server_sanity_test(self):
    print 'Basic server television test not implemented'
    return True

  def local_sanity_test(self, out_file):
    print 'Basic local television test not implemented'
    return True
