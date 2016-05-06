#!/usr/bin/python
# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

import errno
import os
import re
import subprocess
import sys

IOTA_ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '../'))
SCHEMA_ROOT_SEARCH = ['../weave_schema', '../weave-schema', '../schema']

def get_schema_root():
  path = os.environ.get('WEAVE_SCHEMA_ROOT', '')
  if path:
    return path

  for candidate in SCHEMA_ROOT_SEARCH:
    path = os.path.join(IOTA_ROOT, candidate, 'tools/gwvc')
    if os.path.isfile(path) and os.access(path, os.X_OK):
      return os.path.realpath(os.path.join(IOTA_ROOT, candidate))

  raise Exception('Unable to locate weave schema repo in WEAVE_SCHEMA_PATH '
                  'or %s' % ', '.join(SCHEMA_ROOT_SEARCH))

def mkdir_p(path):
  try:
    os.makedirs(path)
  except OSError as exc:  # Python >2.5
    if exc.errno == errno.EEXIST and os.path.isdir(path):
      pass
    else:
      raise

def enable_write(filename):
  return subprocess.call(
      ['chmod', '--silent', '+w', filename])

def disable_writes(filenames):
  return subprocess.call(
      ['chmod', '-w'] + filenames)

def update_schema(schema_root):
  return subprocess.call(
      [os.path.join(schema_root, 'tools/gwvc'), 'update']) == 0

def clang_format(files):
  return subprocess.call(['clang-format', '--style=file', '-i', '--'] +
                         files) == 0

def generate_code(schema_root):
  import gwv.compiler as compiler
  import gwv.schema as schema
  from iota_generator import IotaGenerator

  traits = schema.Traits()
  filenames = compiler.glob_r(os.path.join(schema_root, 'gen/pb/'), '*.pb')
  for filename in filenames:
    traits.add_file(filename)

  generated_files = []

  for trait in traits.values():
    basename = os.path.basename(trait.file_desc.name)
    basename = re.sub(r'\.proto$', '', basename)
    basename = trait.vendor_mnemonic + '_' + basename
    header_file = os.path.join(
        IOTA_ROOT, 'include/iota/trait/gen/', basename + '.h')

    generator = IotaGenerator(trait)
    print 'INFO: Trait header: %s' % header_file[len(IOTA_ROOT) + 1:]
    generated_files.append(header_file)
    mkdir_p(os.path.dirname(header_file))
    enable_write(header_file)
    file = open(header_file, 'wb')
    file.write(generator.dot_h())
    file.close()

    source_file = os.path.join(
        IOTA_ROOT, 'src/trait/gen/', basename + '.c')
    print 'INFO: Trait source: %s' % source_file[len(IOTA_ROOT) + 1:]
    generated_files.append(source_file)
    mkdir_p(os.path.dirname(source_file))
    enable_write(source_file)
    file = open(source_file, 'wb')
    file.write(generator.dot_c(
        'iota/trait/gen/' + os.path.basename(header_file)))
    file.close()

  return generated_files

def main():
  schema_root = get_schema_root()

  if not update_schema(schema_root):
    print "Error compiling schema."
    return

  sys.path.append(os.path.join(IOTA_ROOT, 'tools/lib'))
  sys.path.append(os.path.join(schema_root, 'tools/lib'))

  files = generate_code(schema_root)

  if not clang_format(files):
    print "Error formatting files."
    return

  disable_writes(files)

if __name__ == '__main__':
  main()
