#!/usr/bin/python
# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Small script to de-compact JSON text compacted by our ::testing::CompactJson
function.

Sometimes useful if you need to update tests agree with new expectations.  Copy
the actual string from a test failure message as the first argument to this
script:

  ./tools/expand_json.py "...actual-string..."

And it'll print reasonably formatted JSON text which you can copy back into the
expected value in the failing testcase.
"""
import sys

def expand_json(s, leading_indent, indent_str):
  rv = leading_indent
  indent_level = '  '
  indent = ''

  for ch in s:
    if ch == '{':
      rv += ch
      indent += indent_level
      rv += '\n' + leading_indent + indent
    elif ch == '}':
      indent = indent[0:-len(indent_level)]
      rv += '\n' + leading_indent + indent
      rv += ch
    elif ch == ',':
      rv += ch
      rv += '\n' + leading_indent + indent
    elif ch == ':':
      rv += ': '
    else:
      rv += ch

  return rv.rstrip()

if __name__ == '__main__':
  import argparse
  parser = argparse.ArgumentParser(description='JSON De-Compactor')
  parser.add_argument('json', type=str,
                      help='The JSON source to de-compact.')
  parser.add_argument('-l', type=str, default='',
                      help='The leading indent level for each line.')
  parser.add_argument('-i', type=str, default='  ',
                      help='The indentation string appended for each level of '
                      'input.')
  args = parser.parse_args()
  print expand_json(args.json, args.l, args.i)
