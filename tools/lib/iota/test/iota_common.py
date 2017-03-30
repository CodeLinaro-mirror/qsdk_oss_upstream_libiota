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

"""Common methods for test and build framework."""

from host import Host
from mw import Mw300
from qc import Qc4010


PLATFORM_CLASSES = [
    Mw300,
    Host,
    Qc4010
]


def init_board_type(platform_type, usb_port, args=None):
  """Initialize board based on platform type and return."""
  print 'Platform setup start'
  if platform_type == 'mw':
    boardobj = Mw300(usb_port, args)
  elif platform_type == 'qc':
    boardobj = Qc4010(usb_port, args)
  elif platform_type == 'host':
    boardobj = Host(args)
  else:
    boardobj = None

  assert boardobj is not None, 'Board Object cannot be None.'

  print ('Device name: ' + boardobj.get_long_name() + ' (' +
         boardobj.get_short_name() + ')')
  return boardobj
