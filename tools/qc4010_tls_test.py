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

WIFI_SSID = 'tls-test'
WIFI_PASSWORD = 'tls-test'
WLAN_CONNECT_TIMEOUT_SECS = 30
COMMAND_TIMEOUT_SECS = 30
REGISTRATION_TIMEOUT_SECS = 30
WAIT_AFTER_REGISTRATION_SECS = 10
WAIT_AFTER_FLASH_SECS = 10
WAIT_AFTER_CONNECT_SECS = 5

VM_SCRIPT_COMMAND = ['ssh', 'iota', '--', '/home/iota/vm_script.sh']

IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
ROOT_CERTS_BIN = os.path.join(IOTA_ROOT, 'src/root_certs_bin.c')
CERTS_COPY_COMMAND = ['scp', ROOT_CERTS_BIN, 'iota:~/libiota/src']
CERTGEN_TOOL = os.path.join(IOTA_ROOT, 'tools/certgen.py')
GEN_CERTS_COMMAND = ['python', CERTGEN_TOOL]

VM_SCRIPT = '''#!/bin/bash

# Build libiota light example.
export IOTA_OAUTH2_KEYS_HEADER=~/libiota/iota_oauth2_keys.h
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

NUM_MITM_ATTACKS = 10

def generate_certs(tls_mitm_test):
  if tls_mitm_test:
    GEN_CERTS_COMMAND.append('--tls_mitm_test')

  rv = subprocess.call(GEN_CERTS_COMMAND)
  if rv != 0:
    print('could not generate test certs')
    sys.exit(rv)

  rv = subprocess.call(CERTS_COPY_COMMAND)
  if rv != 0:
    print('could not copy root certs to the VM')
    sys.exit(rv)


def build_and_flash(args):
  path_var = args.vm_script_path

  # make sure the vm script file exists.
  if not args.vm_script_path:
    print('Missing required argument: --vm_script_path')
    sys.exit(1)

  with open(path_var, 'wb') as vm_script_file:
    vm_script_file.write(VM_SCRIPT)

  # Generate new certs for MITM test and copy to the VM
  generate_certs(True)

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
    # Regenerate certificates excluding self signed CA.
    print('Regenerating certificates without self signed CA')
    generate_certs(False)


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
  device.send('iota-connect %(ssid)s %(password)s\r' %
      {'ssid'     : WIFI_SSID,
       'password' : WIFI_PASSWORD})
  device.expect(r'\[\d+ daemon.c:\d+\] Daemon connected',
                timeout=WLAN_CONNECT_TIMEOUT_SECS)

  # Give extra time for wifi connection to complete. Otherwise, iota-register
  # occassionally runs before wifi connection is complete.
  time.sleep(WAIT_AFTER_CONNECT_SECS)
  print('Connected to WLAN')


def run_tls_mitm_test(device, num_mitm_attacks):
  # Connect to MITM router. tls-test is a RPi3 access point, running the
  # nogotofail MITM service. It cycles through num_mitm_attacks, and attempts
  # a new attack on each subsequent TLS handshake attempt.
  connect_to_wifi(device)
  return_value = 0
  # Right now, TLS can fail with either 'Failed to clear previous headers' or
  # 'Error connecting to www.googleapis.com'
  tls_fail = r'\[\d+ qc_httpc.c:\d+\] (?:Failed to clear previous headers|' \
             r'Error connecting to *)'

  for i in range(0, num_mitm_attacks):
    device.send('iota-register "test"\r')

    # Wait until TLS handshake fails
    try:
      device.expect(tls_fail, timeout=COMMAND_TIMEOUT_SECS)
    except pexpect.TIMEOUT:
      print('CRITICAL: TLS stack is vulnerable to a MITM attack!')
      print('See ~/nogotofail/log/*.log on the router for more information')
      return_value = -1
      continue
    except Exception:
      print('Unexpected error occurred.')
      sys.exit(1)

  return return_value


def main(args):
  serial_device = args.usb_port
  log_file = args.log_file

  if args.build_source:
    build_and_flash(args)

  # Open a connection to the qc4010
  print('Connecting to qc4010')
  ser = open_serial(serial_device)
  device = pexpect.fdpexpect.fdspawn(ser, timeout=SERIAL_TIMEOUT_SECS)
  device.logfile = file(log_file, 'w')

  if run_tls_mitm_test(device, args.num_mitm_attacks) == 0:
    print('All tests passed.')

  device.close()


def parse_args():
  """Parse command line."""
  parser = argparse.ArgumentParser(
      description='Iota QC4010 TLS MITM Test.')
  parser.add_argument(
      '-p', '--usb_port',
      help='USB device of the QC4010 (defaults to %s)' % SERIAL_DEVICE,
      type=str, default=SERIAL_DEVICE)
  parser.add_argument(
      '-l', '--log_file',
      help='interaction log file (defaults to /tmp/qc4010-log.txt)',
      type=str, default='/tmp/qc4010-log.txt')

  parser.add_argument(
      '--num_mitm_attacks',
      help='number of MITM attacks notogofail.mitm is configured to run.',
      type=int, default=NUM_MITM_ATTACKS)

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
