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

"""Marvell device specific code."""

import os
import subprocess
import time
from device import Device
import pexpect.fdpexpect
import serial
import test_context

SERIAL_DEVICE = '/dev/ttyUSB2'
BUILD_COMMAND = ['make', '-j', 'APP=sdk/libiota/examples/mw302/iota_samples.mk',
                 'CYASSL_FEATURE_PACK=fp5']
CLEAN_COMMAND = ['make', '-j', 'clean']
FLASH_PROG = 'sdk/tools/OpenOCD/flashprog.py'
SERIAL_TIMEOUT_SECS = 10
WLAN_CONNECT_TIMEOUT_SECS = 30
WAIT_AFTER_FLASH_SECS = 10
WAIT_AFTER_RESET_SECS = 3


class Mw300(Device):
  """Mw300 device specific code."""

  def __init__(self, usb_port, marvell_sdk_root):
    Device.__init__(self, 'mw', 'Marvell - Mw300')
    self.sdk_dir = marvell_sdk_root

    self.usb_port = usb_port
    # Set default usb port if not present
    if not self.usb_port:
      self.usb_port = SERIAL_DEVICE

  def __get_sdk_dir(self):
    # make sure the sdk_directory exists
    if not self.sdk_dir:
      raise IOError('marvell_sdk_root not defined')

    self.sdk_dir = os.path.expanduser(self.sdk_dir)
    if not os.path.isdir(self.sdk_dir):
      raise IOError(self.sdk_dir + ' is not a valid directory')

    return self.sdk_dir

  def build(self):
    print 'Marvell build start'
    sdk_dir = self.__get_sdk_dir()
    subprocess.check_call(CLEAN_COMMAND, cwd=sdk_dir)
    subprocess.check_call(BUILD_COMMAND, cwd=sdk_dir)
    print 'Marvell build done'

  def flash(self):
    print 'Flashing Marvell board'
    sdk_dir = self.__get_sdk_dir()

    # TODO(shyamsundarp): It would be good to avoid flashing layout, boot2,
    # wififw as these are needed only in cases where the sdk is changed.
    # An option to only flash the iota binary would significantly reduce the
    # flash time.
    flash_command = [
        FLASH_PROG, '-l', 'sdk/libiota/examples/mw302/framework/layout.txt',
        '--boot2', 'bin/mw300_defconfig/boot2.bin',
        '--wififw', 'wifi-firmware/mw30x/mw30x_uapsta_14.76.36.p103.bin.xz',
        '--mcufw',
        'bin/mw300_defconfig/mw300_rd/iota_light.bin',
        '-r']
    print flash_command

    subprocess.check_call(flash_command, cwd=sdk_dir)
    time.sleep(WAIT_AFTER_FLASH_SECS)

  def __open_serial(self, serial_device):
    ser = serial.Serial(serial_device, 115200, timeout=SERIAL_TIMEOUT_SECS)
    if ser is None:
      raise IOError('Failed to open serial connection with device')
    return ser

  def wait_for_shell(self):
    return test_context.send_and_expect(self.device_fd, '\r\r', '# ')

  def disconnect_wifi(self):
    self.device_fd.send('help\r')
    return test_context.send_and_expect(self.device_fd,
                                        'wlan-disconnect\r', '# ')

  # Reset and wait till Iota init is done
  def reset(self):
    rv = test_context.send_and_expect(self.device_fd, 'pm-reboot\r',
                                      test_context.reset_expect())
    time.sleep(WAIT_AFTER_RESET_SECS)
    return rv

  def connect(self, log_file, binary_path=None, instance_name=None):
    # Open a connection to the mw302
    print 'Connecting to mw302'
    self.ser = self.__open_serial(self.usb_port)
    self.device_fd = pexpect.fdpexpect.fdspawn(self.ser,
                                               timeout=SERIAL_TIMEOUT_SECS)
    if self.device_fd is None:
      raise IOError('Failed to create pexpect object')
    self.device_fd.logfile = file(log_file, 'w')

