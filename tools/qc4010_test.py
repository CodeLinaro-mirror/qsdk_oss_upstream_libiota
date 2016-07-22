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
import re
import subprocess
import sys
import time
import traceback

import pexpect.fdpexpect
import serial


SERIAL_DEVICE = '/dev/ttyUSB1'
SERIAL_TIMEOUT_SECS = 10

WIFI_SSID = 'GoogleGuest'
WIFI_PASSWORD = None
WLAN_CONNECT_TIMEOUT_SECS = 30
COMMAND_TIMEOUT_SECS = 30
REGISTRATION_TIMEOUT_SECS = 30
WAIT_AFTER_REGISTRATION_SECS = 10
WAIT_AFTER_FLASH_SECS = 10

WEAVE_CLIENT = 'weave_client.sh'
TICKET_COMMAND = ['device', '-n']
ON_COMMAND = ['command', '-n', 'onOff.setConfig', 'state=on', '-d']
OFF_COMMAND = ['command', '-n', 'onOff.setConfig', 'state=off', '-d']

WEAVE_ROOT = 'https://www.googleapis.com/weave/v1/'


def open_serial(serial_device):
  ser = serial.Serial(serial_device, 115200, timeout=SERIAL_TIMEOUT_SECS)
  return ser


def get_ticket(weave_client):
  ticket_command = [weave_client]
  ticket_command.extend(TICKET_COMMAND)
  print(ticket_command)

  weave_output = subprocess.check_output(ticket_command)
  print(weave_output)

  m = re.match('.*Ticket ID: *([-0-9a-f]+)', weave_output)
  if m:
    return m.group(1)

  raise Exception('Failed to get registration ticket')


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
  weave_client = args.weave_client
  serial_device = args.usb_port
  log_file = args.log_file

  # Open a connection to the qc4010
  print('Connecting to qc4010')
  ser = open_serial(serial_device)
  device = pexpect.fdpexpect.fdspawn(ser, timeout=SERIAL_TIMEOUT_SECS)
  device.logfile = file(log_file, 'w')

  connect_to_wifi(device)

  # Get a registration ticket
  ticket = get_ticket(weave_client)

  print('Attempting to register device')

  device.send('iota-register %s\r' % ticket)

  # Look for the a request to the server with the device id
  device.expect([WEAVE_ROOT + r'commands/queue\?deviceId=([-a-f0-9]{10,})',
                 WEAVE_ROOT + r'commands/([-a-f0-9]{10,})',
                 WEAVE_ROOT + r'devices/([-a-f0-9]{10,})'],
                timeout=WLAN_CONNECT_TIMEOUT_SECS)

  device_id = ''
  if device.match:
    device_id = device.match.group(1)
    print('Registration successful.  The device id is %s' % device_id)
  else:
    print('Device id not found in ' + device.before)
    device.close()
    return -1

  time.sleep(WAIT_AFTER_REGISTRATION_SECS)

  on_command = [weave_client] + ON_COMMAND + [device_id]
  print('Sending on command %s' % on_command)
  subprocess.check_output(on_command)
  device.expect(r'\[iota_light.c:\d+\] turning light on',
                timeout=COMMAND_TIMEOUT_SECS)
  print('On command succeeded')

  off_command = [weave_client] + OFF_COMMAND + [device_id]
  print('Sending off command %s' % off_command)
  subprocess.check_output(off_command)
  device.expect(r'\[iota_light.c:\d+\] turning light off',
                timeout=COMMAND_TIMEOUT_SECS)
  print('Off command succeeded')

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
  parser.add_argument(
      '-w', '--weave_client',
      help='path to weave_client.sh if it is not in $PATH',
      type=str, default=WEAVE_CLIENT)

  return parser.parse_args()


if __name__ == '__main__':
  main(parse_args())
