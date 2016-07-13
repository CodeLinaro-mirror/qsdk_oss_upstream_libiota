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

import argparse
from os import path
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
COMMAND_TIMEOUT_SECS = 10
REGISTRATION_TIMEOUT_SECS = 30
WAIT_AFTER_REGISTRATION_SECS = 10
WAIT_AFTER_FLASH_SECS = 10

WEAVE_CLIENT = 'weave_client.sh'
TICKET_COMMAND = ['device', '-n']
ON_COMMAND = ['command', '-n', 'onOff.setConfig', 'state=on', '-d']
OFF_COMMAND = ['command', '-n', 'onOff.setConfig', 'state=off', '-d']
BRIGHTNESS_COMMAND = ['command', '-n', 'brightness.setConfig',
                      'brightness=0.88', '-d']

SOURCE_SYNC_COMMAND = ['git', 'pull']

CLEAN_COMMAND = ['make', '-j', 'clean']
DEVICE_NAME = 'device_under_test'

# Keys taken from the light example.
# Keys owners:
#   avakulenko@google.com
#   gene@chromium.org
#   vitalybuka@chromium.org
OAUTH2_API_KEY = 'AIzaSyACK3oZtmIylUKXiTMqkZqfuRiCgQmQSAQ'
OAUTH2_CLIENT_ID = (
    '338428340000-vkb4p6h40c7kja1k3l70kke8t615cjit.apps.googleusercontent.com')
OAUTH2_CLIENT_SECRET = 'LS_iPYo_WIOE0m2VnLdduhnx'
EXTRA_CFLAGS = (
    'EXTRA_CFLAGS= '
    '-DDEVICE_NAME=\\"%s\\" -DOAUTH2_API_KEY=\\"%s\\" '
    '-DOAUTH2_CLIENT_ID=\\"%s\\" -DOAUTH2_CLIENT_SECRET=\\"%s\\"'
    % (DEVICE_NAME, OAUTH2_API_KEY, OAUTH2_CLIENT_ID, OAUTH2_CLIENT_SECRET))
BUILD_COMMAND = ['make', '-j', 'APP=sdk/libiota/examples/mw302/iota_samples.mk',
                 EXTRA_CFLAGS]

FLASH_PROG = 'sdk/tools/OpenOCD/flashprog.py'
FLASH_BOOT2_PATHS = ['bin/mw300_defconfig/mw300_rd/boot2.bin',
                     'bin/mw300_defconfig/boot2.bin']

WEAVE_ROOT = 'https://www.googleapis.com/weave/v1/'


def sync_source():
  subprocess.check_call(SOURCE_SYNC_COMMAND)


def build_and_flash(args):
  sdk_dir = args.marvell_sdk_root
  # make sure the sdk_directory exists
  if not sdk_dir:
    print 'must define the marvell_sdk_root'
    sys.exit(1)

  sdk_dir = path.expanduser(sdk_dir)

  if not path.isdir(sdk_dir):
    print '%s is not a directory' % sdk_dir
    sys.exit(1)

  if args.build_source:
    # Always clean the source
    subprocess.check_call(CLEAN_COMMAND, cwd=sdk_dir)
    subprocess.check_call(BUILD_COMMAND, cwd=sdk_dir)

  print 'flashing the device... (okay not really)'

  boot2_loc = None
  # discover the location of boot2.bin
  for boot2_path in FLASH_BOOT2_PATHS:
    if path.isfile(path.join(sdk_dir, boot2_path)):
      boot2_loc = boot2_path
      break

  if boot2_loc is None:
    print 'unable to find boot2.bin required to flash device'
    sys.exit(1)

  flash_command = [
      FLASH_PROG, '-l', 'sdk/libiota/examples/mw302/common/layout.txt',
      '--boot2', boot2_loc,
      '--wififw', 'wifi-firmware/mw30x/mw30x_uapsta_14.76.36.p84.bin.xz',
      '--mcufw',
      'bin/mw300_defconfig/mw300_rd/iota_dimmer_codelab_solution.bin',
      '-r']
  print flash_command

  subprocess.check_call(flash_command, cwd=sdk_dir)
  time.sleep(WAIT_AFTER_FLASH_SECS)


def open_serial(serial_device):
  ser = serial.Serial(serial_device, 115200, timeout=SERIAL_TIMEOUT_SECS)
  return ser


def get_ticket(weave_client):
  ticket_command = [weave_client]
  ticket_command.extend(TICKET_COMMAND)
  print ticket_command

  weave_output = subprocess.check_output(ticket_command)
  print weave_output

  m = re.match('.*Ticket ID: *([-0-9a-f]+)', weave_output)
  if m:
    return m.group(1)

  raise Exception('Failed to get registration ticket')


def connect_to_wifi(device):
  # Connect the mw302 to WiFi
  device.send('\r\r')
  try:
    device.expect('# ')
    print 'Connected to device'
  except pexpect.TIMEOUT:
    print ('Complete "MW300 Integration Test Design" document setup '
           'before running this script. \n')
    print traceback.format_exc()
    sys.exit(1)

  # Drop the previous WLAN connection
  device.send('wlan-disconnect\r')
  device.expect('# ')
  print 'Disconnected from WLAN'

  # Connect to the WLAN
  device.send('iota-connect GoogleGuest\r')
  device.expect(r'\[iota_daemon\] Daemon connected',
                timeout=WLAN_CONNECT_TIMEOUT_SECS)
  print 'Connected to WLAN'


def main(args):
  weave_client = args.weave_client
  serial_device = args.usb_port
  log_file = args.log_file

  if args.sync_source:
    sync_source()

  if args.build_source or args.flash_device:
    build_and_flash(args)

  # Open a connection to the mw302
  print 'Connecting to mw302'
  ser = open_serial(serial_device)
  device = pexpect.fdpexpect.fdspawn(ser, timeout=SERIAL_TIMEOUT_SECS)
  device.logfile = file(log_file, 'w')

  connect_to_wifi(device)

  # Get a registration ticket
  ticket = get_ticket(weave_client)

  print 'Attempting to register device'

  device.send('iota-register %s\r' % ticket)

  # Look for the a request to the server with the device id
  device.expect([WEAVE_ROOT + r'commands/queue\?deviceId=([-a-f0-9]{10,})',
                 WEAVE_ROOT + r'commands/([-a-f0-9]{10,})',
                 WEAVE_ROOT + r'devices/([-a-f0-9]{10,})'],
                timeout=WLAN_CONNECT_TIMEOUT_SECS)

  device_id = ''
  if device.match:
    device_id = device.match.group(1)
    print 'Registration successful.  The device id is %s' % device_id
  else:
    print 'Device id not found in ' + device.before
    device.close()
    return -1

  time.sleep(WAIT_AFTER_REGISTRATION_SECS)

  on_command = [weave_client] + ON_COMMAND + [device_id]
  # TODO(dkhawk) move execution to a background thread and delay start
  print 'Sending on command %s' % on_command
  subprocess.check_output(on_command)
  device.expect(r'\[iota_light\] turning light on',
                timeout=COMMAND_TIMEOUT_SECS)
  print 'On command succeeded'

  off_command = [weave_client] + OFF_COMMAND + [device_id]
  # TODO(dkhawk) move execution to a background thread and delay start
  print 'Sending off command %s' % off_command
  subprocess.check_output(off_command)
  device.expect(r'\[iota_light\] turning light off',
                timeout=COMMAND_TIMEOUT_SECS)
  print 'Off command succeeded'

  brightness_command = [weave_client] + BRIGHTNESS_COMMAND + [device_id]
  print 'Sending brightness command %s' % brightness_command
  subprocess.check_output(brightness_command)
  device.expect(r'\[iota_light\] Bright',
                timeout=COMMAND_TIMEOUT_SECS)
  print 'Brightness command succeeded'

  device.close()


def parse_args():
  """Parse command line."""
  parser = argparse.ArgumentParser(
      description='Iota MW302 Integration Test.')
  parser.add_argument(
      '-w', '--weave_client',
      help='path to weave_client.sh if it is not in $PATH',
      type=str, default=WEAVE_CLIENT)
  parser.add_argument(
      '-p', '--usb_port',
      help='USB device of the MW302 (defaults to %s)' % SERIAL_DEVICE,
      type=str, default=SERIAL_DEVICE)
  parser.add_argument(
      '-l', '--log_file',
      help='interaction log file (defaults to /tmp/mw302-log.txt)',
      type=str, default='/tmp/mw302-log.txt')
  parser.add_argument('--sync_source', dest='sync_source', action='store_true')
  parser.add_argument(
      '--no_sync_source', dest='sync_source', action='store_false')
  parser.set_defaults(sync_source=False)

  parser.add_argument(
      '--marvell_sdk_root', help='Directory holding the Marvell SDK (required'
      ' if building or flashing)',
      type=str)

  parser.add_argument(
      '--build_source', dest='build_source', action='store_true')
  parser.add_argument(
      '--no_build_source', dest='build_source', action='store_false')
  parser.set_defaults(build_source=False)

  parser.add_argument(
      '--flash_device', dest='flash_device', action='store_true')
  parser.add_argument(
      '--no_flash_device', dest='flash_device', action='store_false')
  parser.set_defaults(flash_device=False)

  return parser.parse_args()


if __name__ == '__main__':
  main(parse_args())
