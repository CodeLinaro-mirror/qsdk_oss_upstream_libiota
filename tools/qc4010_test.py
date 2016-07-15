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
# Python integration test script for QC4010

from __future__ import print_function

import argparse
import sys
import traceback

import pexpect.fdpexpect
import serial


SERIAL_DEVICE = '/dev/ttyUSB1'
SERIAL_TIMEOUT_SECS = 10

WLAN_CONNECT_TIMEOUT_SECS = 30


def open_serial(serial_device):
  ser = serial.Serial(serial_device, 115200, timeout=SERIAL_TIMEOUT_SECS)
  return ser


def connect_to_wifi(device):
  # Connect the qc4010 to WiFi
  device.send('\r\r')
  try:
    device.expect('shell> ')
  except pexpect.TIMEOUT:
    print('Complete "QC4010 Integration Test Design" document setup '
          'before running this script.\n')
    print(traceback.format_exc())
    sys.exit(1)

  # Connect to the WLAN
  device.send('iota-connect GoogleGuest\r')
  device.expect(r'\[daemon.c:\d+\] Daemon connected',
                timeout=WLAN_CONNECT_TIMEOUT_SECS)
  print('Connected to WLAN')


def main(args):
  serial_device = args.usb_port
  log_file = args.log_file

  # Open a connection to the qc4010
  print('Connecting to qc4010')
  ser = open_serial(serial_device)
  device = pexpect.fdpexpect.fdspawn(ser, timeout=SERIAL_TIMEOUT_SECS)
  device.logfile = file(log_file, 'w')

  connect_to_wifi(device)

  device.close()


def parse_args():
  """Parse command line."""
  parser = argparse.ArgumentParser(
      description='Iota QC4010 Integration Test.')
  parser.add_argument(
      '-p', '--usb_port',
      help='USB device of the QC4010 (defaults to %s)' % SERIAL_DEVICE,
      type=str, default=SERIAL_DEVICE)
  parser.add_argument(
      '-l', '--log_file',
      help='interaction log file (defaults to /tmp/qc4010-log.txt)',
      type=str, default='/tmp/qc4010-log.txt')

  return parser.parse_args()


if __name__ == '__main__':
  main(parse_args())
