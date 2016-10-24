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
import os
import re
import stat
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

VM_SCRIPT_COMMAND = ['ssh', 'iota', '--', '/home/iota/vm_script.sh']

WEAVE_CLIENT = 'weave_client.sh'
TICKET_COMMAND = ['device', '-n']
ON_COMMAND = ['command', '-n', 'onOff.setConfig', 'state=on', '-d']
OFF_COMMAND = ['command', '-n', 'onOff.setConfig', 'state=off', '-d']
BRIGHTNESS_COMMAND = ['command', '-n', 'brightness.setConfig',
                      'brightness=0.88', '-d']

SOURCE_SYNC_COMMAND = ['git', 'pull']

DEVICE_NAME = 'device_under_test'

VM_SCRIPT = '''#!/bin/bash

# Build libiota light example.
cd ~/libiota/examples/qc4010/light/
make clean && make -j8

# Check if tunable file exist, if exist delete the file.
if [ -f /home/iota/4010.tx.2.0_sdk/target/tool/tunable/tunable ]; then
  rm /home/iota/4010.tx.2.0_sdk/target/tool/tunable/tunable
fi

# Check if /tmp/qons folder exist, if exist delete the folder.
if [ -d /tmp/qons ]; then
  rm -rf /tmp/qons
fi

cd ~/4010.tx.2.0_sdk/target/tool/
./qonstruct.sh --qons /tmp/qons

# Start xt-gdb debugger job if not running already.
ps cax | grep xt-gdb
if [ $? -ne 0 ]; then
  cd ~/4010.tx.2.0_sdk/target/image/
  xt-gdb -x gdb.sdk_flash -batch -ex 'target remote localhost:20000' \
  -ex 'sdk_flash /home/iota/4010.tx.2.0_sdk/target/bin/raw_flashimage_AR401X_REV6_IOT_hostless_unidev_singleband_iota_light.bin' \
  -ex reset \
  -ex detach
fi
'''

EXTRA_CFLAGS = ('EXTRA_CFLAGS=-DDEVICE_NAME=\\"%s\\"' % (DEVICE_NAME))

FLASH_PROG = 'sdk/tools/OpenOCD/flashprog.py'
FLASH_BOOT2_PATHS = ['bin/mw300_defconfig/mw300_rd/boot2.bin',
                     'bin/mw300_defconfig/boot2.bin']

WEAVE_ROOT = 'https://www.googleapis.com/weave/v1/'


def sync_source():
  subprocess.check_call(SOURCE_SYNC_COMMAND)


def build_and_flash(args):
  path_var = args.vm_script_path

  # make sure the libiota light example directory exists.
  if not args.libiota_light_dir:
    print('Missing required argument: --libiota_light_dir')
    sys.exit(1)

  # make sure the QC SDK directory exists.
  if not args.qc_sdk_root:
    print('Missing required argument: --qc_sdk_dir')
    sys.exit(1)

  # make sure the vm script file exists.
  if not args.vm_script_path:
    print('Missing required argument: --vm_script_path')
    sys.exit(1)

  fh = open(path_var, 'wb')
  fh.write(VM_SCRIPT)
  fh.close()

  VM_SCRIPT_COPY_COMMAND = ['scp', path_var, 'iota:~']
  rv = subprocess.call(VM_SCRIPT_COPY_COMMAND)
  if rv != 0:
    print('could not copy the vmscript to the VM')
    sys.exit(rv)

  st = os.stat(path_var)
  os.chmod(path_var, st.st_mode | stat.S_IEXEC)

  if args.build_source:
    rv = subprocess.call(VM_SCRIPT_COMMAND)
    if rv != 0:
      print('vmscript.sh exited with status: %s' % rv)
      sys.exit(rv)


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
  # wait for 15 seconds to get connected to dhpc/wifi
  time.sleep(15)
  device.expect(r'\[.*\] Daemon connected',
                timeout=WLAN_CONNECT_TIMEOUT_SECS)
  print('Connected to WLAN')


def main(args):
  weave_client = args.weave_client
  serial_device = args.usb_port
  log_file = args.log_file

  if args.build_source:
    build_and_flash(args)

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

  # check QC SDK firmware version number
  device.send('wmiconfig --version\r')
  # enable free memory check for every 10 minutes
  device.send('iota-debug-stats 600000\r')

  on_command = [weave_client] + ON_COMMAND + [device_id]
  print('Sending on command %s' % on_command)
  subprocess.check_output(on_command)
  device.expect(r'\[.*\] turning light on',
                timeout=COMMAND_TIMEOUT_SECS)
  print('On command succeeded')

  off_command = [weave_client] + OFF_COMMAND + [device_id]
  print('Sending off command %s' % off_command)
  subprocess.check_output(off_command)
  device.expect(r'\[.*\] turning light off',
                timeout=COMMAND_TIMEOUT_SECS)
  print('Off command succeeded')

  brightness_command = [weave_client] + BRIGHTNESS_COMMAND + [device_id]
  print('Sending brightness command %s' % brightness_command)
  subprocess.check_output(brightness_command)
  device.expect(r'\[.*\] Bright',
                timeout=COMMAND_TIMEOUT_SECS)
  print('Brightness command succeeded')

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

  parser.add_argument('--sync_source', dest='sync_source', action='store_true')
  parser.add_argument(
      '--no_sync_source', dest='sync_source', action='store_false')
  parser.set_defaults(sync_source=False)

  parser.add_argument(
      '--libiota_light_dir', help='Directory holding the libiota code (required'
      ' if building light example code)',
      type=str)

  parser.add_argument(
      '--qc_sdk_root', help='Directory holding the QC SDK (required'
      ' if flashing light example code)',
      type=str)

  parser.add_argument(
      '--vm_script_path', help='Path to the vm shell script (required'
      ' if flashing light example code)',
      type=str)

  parser.add_argument(
      '--build_source', dest='build_source', action='store_true')
  parser.add_argument(
      '--no_build_source', dest='build_source', action='store_false')
  parser.set_defaults(build_source=False)

  return parser.parse_args()


if __name__ == '__main__':
  main(parse_args())
