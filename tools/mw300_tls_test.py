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


SERIAL_DEVICE = '/dev/ttyUSB0'
SERIAL_TIMEOUT_SECS = 10

WIFI_SSID = 'tls-test'
WIFI_PASSWORD = 'tls-test'
WLAN_CONNECT_TIMEOUT_SECS = 30
COMMAND_TIMEOUT_SECS = 10
WAIT_AFTER_FLASH_SECS = 10

SOURCE_SYNC_COMMAND = ['git', 'pull']

IOTA_ROOT = path.realpath(path.join(path.dirname(__file__), '../'))
CERTGEN_COMMAND = ['python', 'certgen.py']
TLS_MITM_CERTGEN_COMMAND = ['python', 'certgen.py', '--tls_mitm_test']

CLEAN_COMMAND = ['make', '-j', 'clean']
DEVICE_NAME = 'device_under_test'

BUILD_COMMAND = ['make', '-j', 'APP=sdk/libiota/examples/mw302/iota_samples.mk']

FLASH_PROG = 'sdk/tools/OpenOCD/flashprog.py'
FLASH_BOOT2_PATHS = ['bin/mw300_defconfig/mw300_rd/boot2.bin',
                     'bin/mw300_defconfig/boot2.bin']

NUM_MITM_ATTACKS = 10


def sync_source():
  subprocess.check_call(SOURCE_SYNC_COMMAND)


def build_and_flash(args):
  sdk_dir = args.marvell_sdk_root
  # make sure the sdk_directory exists
  if not sdk_dir:
    print 'must define the marvell_sdk_root'
    sys.exit(1)

  sdk_dir = path.expanduser(sdk_dir)
  iota_tools_dir = path.join(IOTA_ROOT, 'tools')

  if not path.isdir(sdk_dir):
    print '%s is not a directory' % sdk_dir
    sys.exit(1)

  if args.build_source:
    # Generate root CA files for TLS MITM test
    subprocess.check_call(TLS_MITM_CERTGEN_COMMAND, cwd=iota_tools_dir)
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
      FLASH_PROG, '-l', 'sdk/libiota/examples/mw302/framework/layout.txt',
      '--boot2', boot2_loc,
      '--wififw', 'wifi-firmware/mw30x/mw30x_uapsta_14.76.36.p103.bin.xz',
      '--mcufw',
      'bin/mw300_defconfig/mw300_rd/iota_dimmer_codelab_solution.bin',
      '-r']
  print flash_command

  subprocess.check_call(flash_command, cwd=sdk_dir)
  time.sleep(WAIT_AFTER_FLASH_SECS)

  if args.build_source:
    print 'Regenerating certificates without self signed CA'
    subprocess.check_call(CERTGEN_COMMAND, cwd=iota_tools_dir)


def open_serial(serial_device):
  ser = serial.Serial(serial_device, 115200, timeout=SERIAL_TIMEOUT_SECS)
  return ser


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
  device.send('iota-connect %(ssid)s %(password)s\r' %
      {'ssid'     : WIFI_SSID,
       'password' : WIFI_PASSWORD})
  try:
    device.expect(r'\[iota_daemon\] Daemon connected',
                  timeout=WLAN_CONNECT_TIMEOUT_SECS)
  except pexpect.TIMEOUT:
    print 'Unable to connect to wifi'
    sys.exit(1)
  print 'Connected to WLAN'


def run_tls_mitm_test(device, num_mitm_attacks):
  # Connect to MITM router. tls-test is a RPi3 access point, running the
  # nogotofail MITM service. It cycles through num_mitm_attacks, and attempts
  # a new attack on each subsequent TLS handshake attempt.
  connect_to_wifi(device)
  return_value = 0

  for i in range(0, num_mitm_attacks):
    device.send('iota-register "test"\r')

    # Wait until TLS handshake fails
    try:
      device.expect(r'\[httpc\] Error: TLS init failed',
                    timeout=COMMAND_TIMEOUT_SECS)
    except pexpect.TIMEOUT:
      print 'CRITICAL: TLS stack is vulnerable to a MITM attack!'
      print 'See ~/nogotofail/log/*.log on the router for more information'
      return_value = -1
      continue
    except Exception:
      print 'Unexpected error occurred.'
      sys.exit(1)

  return return_value


def main(args):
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

  if run_tls_mitm_test(device, args.num_mitm_attacks) == 0:
    print 'All tests passed.'

  device.close()


def parse_args():
  """Parse command line."""
  parser = argparse.ArgumentParser(
      description='Iota MW302 TLS MITM Tests.')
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
      '--num_mitm_attacks',
      help='number of MITM attacks nogotofail.mitm is configured to run.',
      type=int, default=NUM_MITM_ATTACKS)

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
