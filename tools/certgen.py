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

"""Generates src/root_certs.c based on https://google.pki/roots.pem."""

from __future__ import print_function

import datetime
import errno
import os
import requests
import stat
import subprocess
import sys

# Locate the libiota root directory and set up the python include path so
# we can find the iota_certs library.
IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib'))

# pylint: disable=g-import-not-at-top
from iota_certs import CertificateList
from jinja2 import Environment
from jinja2 import PackageLoader


def get_root_certs():
  """Fetches the list of certificate roots from pki.google.com/roots.pem.

  Raises:
    Exception: If the HTTP status is other than 200 OK.
  Returns:
    A single string containing all of the roots in PEM format.
  """
  r = requests.get('https://pki.google.com/roots.pem')
  if r.status_code != 200:
    raise Exception('%s returned HTTP status: %s' % (r.url, r.status_code))
  return r.text


def enable_write(filename):
  try:
    st_mode = os.stat(filename).st_mode
  except OSError as e:
    if e.errno == errno.ENOENT:
      # Ignore the case where the file doesn't yet exist.
      return
    raise
  mode = stat.S_IMODE(st_mode)
  os.chmod(filename, mode | 0o220)


def disable_write(filename):
  st_mode = os.stat(filename).st_mode
  mode = stat.S_IMODE(st_mode)
  os.chmod(filename, mode & ~0o222)


def clang_format(files):
  return subprocess.call(['clang-format', '--style=file', '-i', '--'] +
                         files) == 0


def write_file(filename, data):
  """Write |data| to |filename| and clean up the C file in the process."""
  enable_write(filename)
  with open(filename, 'wb') as fh:
    fh.write(data + '\n')
  clang_format([filename])
  disable_write(filename)


def main(_argv):
  jinja_env = Environment(
      loader=PackageLoader('iota_certs', 'templates'),
      trim_blocks=True, lstrip_blocks=True,
      line_statement_prefix='%%',
      line_comment_prefix='##')

  cert_list = CertificateList(get_root_certs())
  utcnow = datetime.datetime.utcnow()

  data = {
      'year': str(utcnow.year),
      'certificates': [],
      # The cert that expires first.
      'deadpool_cert': None
  }

  for cert in cert_list:
    data['certificates'].append({
        'comments': cert.comments,
        'subject': cert.subject,
        'not_after': cert.not_after,
        'pem': cert.cert_pem_string,
    })

    if (not data['deadpool_cert'] or
        cert.not_after < data['deadpool_cert']['not_after']):
      data['deadpool_cert'] = data['certificates'][-1]

  dot_c = jinja_env.get_template('root_certs_pem.template.c')
  output_filename = os.path.join(IOTA_ROOT, 'src', 'root_certs_pem.c')
  write_file(output_filename, dot_c.render(data))

  print('%s root certificates.' % (len(cert_list)))
  print('Earliest cert expiration:')
  print('  Date: %s' % data['deadpool_cert']['not_after'])
  print('  Subject: %s' % data['deadpool_cert']['subject'])


if __name__ == '__main__':
  sys.exit(main(sys.argv[1:]))
