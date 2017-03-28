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

"""Build and flash tool for supported platforms."""
import argparse
import os
import sys

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib/iota/test'))

# pylint: disable=g-import-not-at-top
import iota_common


def parse_args():
  """Parse command line."""
  parser = argparse.ArgumentParser(
      description='Iota Build and Flash script.')

  parser.add_argument(
      '--iota_device_type',
      help='Iota Device type. Eg., light, hvac_controller',
      default='light', type=str)
  parser.add_argument(
      '--build_source', dest='build_source', action='store_true')
  parser.add_argument(
      '--no_build_source', dest='build_source', action='store_false')
  parser.set_defaults(build_source=False)
  parser.add_argument(
      '--build_flags', type=str,
      help='Pass Extra common flags to make. Eg., \'-DIOTA_LOG_HTTP_PACKETS\''
      ' or \'-DIOTA_LOG_LEVEL=IOTA_LOG_LEVEL_DEBUG -DIOTA_LOG_HTTP_PACKETS\'')

  platform_parser = parser.add_subparsers(
      help='platform subcommand to execute', dest='platform')

  for platform_cls in iota_common.PLATFORM_CLASSES:
    platform_cls.init_args(platform_parser)

  return parser.parse_args()


def main(args):
  devobj = iota_common.init_board_type(args.platform, None, args)
  if args.build_source:
    flags = 'EXTRA_COMMON_FLAGS=-DAUTOTEST '
    if args.build_flags:
      flags += args.build_flags
    devobj.build(args.iota_device_type, flags)

  devobj.flash(args.iota_device_type)

if __name__ == '__main__':
  main(parse_args())
