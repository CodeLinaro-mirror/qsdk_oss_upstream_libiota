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

"""Test framework code."""

import argparse
import re
import subprocess
import time
import iota_common
import pexpect.fdpexpect

WEAVE_CLIENT = 'weave_client.sh'
WEAVE_ROOT = 'https://www.googleapis.com/weave/v1/'
TICKET_COMMAND = ['device', '-n']
WLAN_CONNECT_TIMEOUT_SECS = 30
WAIT_AFTER_REGISTRATION_SECS = 10
COMMAND_TIMEOUT_SECS = 10
REGISTRATION_TIMEOUT_SECS = 20
WIFI_SSID = 'GoogleGuest-Legacy'
WIFI_PASSWORD = None
DELAY_DEFAULT = 0
LOGFILE_DEFAULT = '/tmp/iotatest-log.txt'
NUM_MITM_ATTACKS = 10
MAX_REGISTRATION_TRIES = 3
IOTA_DAEMON_CREATE_CLI_CMD = 'iota-daemon-create\r'
IOTA_DAEMON_DESTROY_CLI_CMD = 'iota-daemon-destroy\r'
ON_CLI_COMMAND = 'iota-update-power-switch on\r'
OFF_CLI_COMMAND = 'iota-update-power-switch off\r'


class TestContext(object):
  """TestContext handles test framework and device interactions.

  Some methods in this class would raise Exception on failure if those are
  critical to continue the test.
  """

  def _init(self, args):
    """Initialize Test Context object."""

    self.wifi_ssid = args.wifi_ssid
    self.wifi_pwd = args.wifi_pwd

    self.devobj = iota_common.init_device_type(args.device_type,
                                               args.usb_port,
                                               args.sdk_root)

    self.devobj.connect(args.log_file, args.binary_path, args.instance_name)

    if args.wipeout:
      self.device_iota_wipeout()

    self.reset_test = args.reset_test
    if self.reset_test:
      self.reset_device()

    self.delay = args.delay
    self.weave_client = args.weave_client

    print 'TestContext initialized'

  def __init__(self, custom_arg=None, arg_dict=None):
    if custom_arg:
      args = parse_args(custom_arg)
    elif isinstance(arg_dict, dict):
      args = argparse.Namespace()
      def_dict = {'device_type': None,
                  'sdk_root': None,
                  'log_file': LOGFILE_DEFAULT,
                  'weave_client': WEAVE_CLIENT,
                  'wifi_ssid': WIFI_SSID,
                  'wifi_pwd': WIFI_PASSWORD,
                  'usb_port': None,
                  'reset_test': False,
                  'wipeout': False,
                  'force': False,
                  'binary_path': None,
                  'instance_name': None,
                  'delay': DELAY_DEFAULT}
      nm_dict = vars(args)
      nm_dict.update(def_dict)
      nm_dict.update(arg_dict)
    else:
      raise RuntimeError('Wrong arguments passed')

    self._init(args)

  def reset_device(self):
    self.devobj.reset()

    if not self.devobj.wait_for_shell():
      raise RuntimeError('Unable to get shell interface')

  def test_setup(self):
    if self.reset_test:
      self.reset_device()
    return True

  def test_teardown(self):
    time.sleep(self.delay)

  def __get_ticket(self):
    """Use weave_client.sh and generate a regisration ticket."""
    ticket_command = [self.get_weave_client()]
    ticket_command.extend(TICKET_COMMAND)
    print ticket_command

    weave_output = subprocess.check_output(ticket_command)
    print weave_output

    m = re.match('.*Ticket ID: *([-0-9a-f]+)', weave_output)
    if m:
      return m.group(1)

    raise RuntimeError('Failed to get registration ticket')

  def __register(self):
    """Internal function to register a device."""
    # Get a registration ticket
    ticket = self.__get_ticket()

    self.device_iota_wipeout()
    print 'Attempting to register device'
    device_fd = self.get_device_fd()
    cmd = 'iota-register %s\r' % ticket
    self.device_send_and_expect(cmd,
                                [[WEAVE_ROOT +
                                  r'commands/queue\?deviceId=([-a-f0-9]{10,})',
                                  WEAVE_ROOT + r'commands/([-a-f0-9]{10,})',
                                  WEAVE_ROOT + r'devices/([-a-f0-9]{10,})']],
                                REGISTRATION_TIMEOUT_SECS)

    device_id = ''
    if device_fd.match:
      device_id = device_fd.match.group(1)
      print 'Registration successful.  The device id is %s' % device_id
      return device_id
    else:
      print 'Device id not found in ' + device_fd.before
      return None

  def register(self):
    """Method to register a device to weave_server."""
    device_id = None
    tries = 0
    while device_id is None:
      if tries > MAX_REGISTRATION_TRIES:
        raise RuntimeError('Exhausted max tries for registration')
      if tries > 0:
        print 'Retry #%d to register device.' % (tries)
      device_id = self.__register()
      tries += 1
    time.sleep(WAIT_AFTER_REGISTRATION_SECS)
    self.device_id = device_id
    return self.device_id

  def get_delay(self):
    return self.delay

  def get_weave_client(self):
    return self.weave_client

  def get_device_fd(self):
    if self.devobj:
      return self.devobj.get_device_fd()
    else:
      return None

  def device_send_and_expect(self, command, expect_pattern,
                             tmout=COMMAND_TIMEOUT_SECS):
    return send_and_expect(self.get_device_fd(), command, expect_pattern, tmout)

  def build_weave_client_cmd(self, command):
    return [self.get_weave_client()] + command + [self.device_id]

  def weave_client_send_and_expect(self, command, expect_pattern,
                                   tmout=COMMAND_TIMEOUT_SECS):
    """Send commands through weave_client and expect using device_fd."""
    cmd = self.build_weave_client_cmd(command)
    print 'Sending weave_client command: %s' % cmd
    subprocess.check_output(cmd)
    device_fd = self.get_device_fd()
    return expect_pattern_list(device_fd, expect_pattern, tmout)

  def connect_to_wifi(self):
    """Method to connect platform to wifi using credentials passed."""
    if not self.devobj.wait_for_shell():
      raise RuntimeError('Unable to get shell interface')

    if not self.devobj.disconnect_wifi():
      raise RuntimeError('Unable to disconnect wifi')

    cmd = ''
    if self.wifi_pwd:
      cmd = 'iota-connect %s %s\r' % (self.wifi_ssid, self.wifi_pwd)
    else:
      cmd = 'iota-connect %s\r' % self.wifi_ssid

    if self.device_send_and_expect(cmd, [r'\[.*\] Daemon connected'],
                                   WLAN_CONNECT_TIMEOUT_SECS) is False:
      raise RuntimeError('Unable to connect to wifi')
    print 'Connected to WLAN'

  def device_iota_wipeout(self):
    if not self.devobj.wait_for_shell():
      raise RuntimeError('Unable to get shell interface')
    if self.device_send_and_expect(
        'iota-wipeout\r', [r'\[.*\] Wipeout complete']) is False:
      raise RuntimeError('Unable to wipeout')
    if not self.devobj.wait_for_shell():
      raise RuntimeError('Unable to get shell interface')

  def verify_device_resource_output(self, test_delay, out_file, expect_list):
    test_success = True
    device_fd = self.get_device_fd()
    weave_client_cmd = ' '.join([self.get_weave_client(), 'device', '-s',
                                 '-v', '-d', self.device_id])

    # As we don't expect specific output when a command is sent. We need the below
    # block of code to fetch serial output to logfile.
    try:
      device_fd.expect(pexpect.EOF, timeout=test_delay)
      raise error.TestFail('Failed due to unexpected error in serial output')
    except pexpect.TIMEOUT:
      # Normal behavior
      pass
    except:
      raise error.TestFail('Failed due to unexpected error in serial output')

    # Check server state after delay so that enough time is provided for
    # state to be updated.
    weave_client_output = pexpect.spawn(weave_client_cmd,
                                        logfile=file(out_file, 'a'))
    try:
      for pattern in expect_list:
        weave_client_output.expect(pattern)
    except:
      test_success = False
    finally:
      weave_client_output.expect(pexpect.EOF)
    return test_success

  def verify_powerswitch_server_changes(self, test_delay, out_file, is_on):
    expect_list = ['\'components\'', '\'powerSwitch\'']
    if is_on:
      expect_list.append('\'state\': \'on\'')
    else:
      expect_list.append('\'state\': \'off\'')
    return self.verify_device_resource_output(test_delay, out_file, expect_list)

  def verify_firmware_version(self, test_delay, out_file, ver):
    expect_list = ['\'components\'', '\'device\'', '\'firmwareVersion\': \'%s\'' % ver]
    return self.verify_device_resource_output(test_delay, out_file, expect_list)

  def verify_connection_status_online(self, test_delay, out_file):
    expect_list = [r'Connection status:.*online']
    return self.verify_device_resource_output(test_delay, out_file, expect_list)


def expect_pattern_list(device_fd, expect_pattern, tmout):
  for pattern in expect_pattern:
    try:
      device_fd.expect(pattern, timeout=tmout)
    except pexpect.TIMEOUT:
      print 'Command timed out.'
      return False

  print 'Command succeeded.'
  return True


def send_and_expect(device_fd, command, expect_pattern,
                    tmout=COMMAND_TIMEOUT_SECS):
  """Send and expect commands using device_fd."""
  print 'Sending device cmd: %s' % command
  device_fd.send(command)

  return expect_pattern_list(device_fd, expect_pattern, tmout)


def reset_expect():
  return [r'\[.*\] Iota Daemon created']


def weave_cmd_arg_constructor(category, field, value):
  cmd = []
  cmd.append('command')
  cmd.append('-n')
  cmd.append(category + '.setConfig')
  cmd.append(field + '=' + value)
  cmd.append('-d')
  return cmd


def parse_args(custom_arg=None):
  """Parse command line."""
  parser = argparse.ArgumentParser(
      description='Iota Test Framework.')

  parser = iota_common.common_args(parser)

  parser.add_argument(
      '-w', '--weave_client',
      help='path to weave_client.sh if it is not in $PATH',
      type=str, default=WEAVE_CLIENT)

  parser.add_argument('--delay', type=int, default=DELAY_DEFAULT)

  parser.add_argument(
      '--wipeout', dest='wipeout', action='store_true')
  parser.add_argument(
      '--no_wipeout', dest='wipeout', action='store_false')
  parser.set_defaults(wipeout=False)

  parser.add_argument(
      '-l', '--log_file',
      help='interaction log file',
      type=str, default=LOGFILE_DEFAULT)

  parser.add_argument(
      '--wifi_ssid', help='wifi AP', type=str, default=WIFI_SSID)
  parser.add_argument(
      '--wifi_pwd', help='wifi pwd', type=str, default=WIFI_PASSWORD)

  parser.add_argument(
      '--reset_before_each_test', dest='reset_test', action='store_true')
  parser.add_argument(
      '--no_reset_before_each_test', dest='test_test', action='store_false')
  parser.set_defaults(reset_test=False)

  parser.add_argument('--binary_path', help='path of host binary',
                      type=str)
  parser.add_argument('--instance_name', help='instance name of host binary',
                      type=str)

  parser.add_argument(
      '-p', '--usb_port',
      help='USB device',
      type=str)

  if custom_arg:
    return parser.parse_args(custom_arg)
  else:
    return parser.parse_args()

