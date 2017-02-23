# Copyright 2017 Google Inc. All rights reserved.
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

"""Stats module."""
import datetime
import logging
import time
import traceback

PRINT_DASH_LENGTH = 40


def print_var(fd, name, value, level):
  fd.write('%s%s=%s' % (' ' * level, name, value.val))
  if value.group:
    fd.write('/%s' % value.group.val)
  fd.write('\n')
  if value.finer_stats:
    fd.write('%s%s_cnt=%s\n' % (' ' * level, name, value.count))
    fd.write('%s%s_min=%s\n' % (' ' * level, name, value.min))
    fd.write('%s%s_max=%s\n' % (' ' * level, name, value.max))
    fd.write('%s%s_avg=%s\n' % (' ' * level, name, value.avg))


class StatsVariable(object):
  """Stats variable class."""

  def __init__(self, finer_stats=False, group=None):
    self._val = 0
    self.finer_stats = finer_stats
    self._count = 0
    self._min = 0
    self._max = 0
    self._group = group

  def add(self, val):
    self._val += val
    if self._group:
      self._group.val += val
    if self.finer_stats:
      self._count += 1
      if val < self._min:
        self._min = val
      if val > self._max:
        self._max = val

  @property
  def group(self):
    return self._group

  @group.setter
  def group(self, group):
    self._group = group

  @property
  def val(self):
    return self._val

  @val.setter
  def val(self, val):
    self._val = val

  @property
  def count(self):
    return self._count

  @property
  def min(self):
    return self._min

  @property
  def max(self):
    return self._max

  @property
  def avg(self):
    if self.count > 0:
      return self.val / self.count
    else:
      return 0


class StatsGroup(StatsVariable):
  """Stats group class for grouping logic."""

  def __init__(self):
    StatsVariable.__init__(self)


class Stats(object):
  """Stats class handles all stats operation for the tests.

  The methods will be generic and is not tied to libiota tests.
  """

  def __init__(self, module=None, print_method=print_var):
    self.module_name = module
    self.stat_dict = {}
    self.set_print_method(print_method)

  def _validate_name(self, name):
    if name is None:
      logging.error('stats variable or module name cannot be None')
      print traceback.print_exc()
      return False
    return True

  def register_variable(self, name, finer_stats=False):
    if not self._validate_name(name):
      return False
    if name in self.stat_dict:
      logging.warning('Re-registering a variable %s.', name)
    self.stat_dict[name] = StatsVariable(finer_stats)
    return True

  def register_module(self, name):
    obj = Stats(name)
    if self.link_module(obj):
      return obj
    else:
      return None

  def link_module(self, stat_obj):
    """Links stat_obj to current object."""
    if stat_obj is None:
      logging.error('stat obj is None')
      print traceback.print_exc()
      return False
    if not isinstance(stat_obj, Stats):
      logging.error('obj passed is not a stat object')
      print traceback.print_exc()
      return False
    if not self._validate_name(stat_obj.module_name):
      return False
    if stat_obj.module_name in self.stat_dict:
      logging.warning('Re-registering a module %s.', stat_obj.module_name)
    self.stat_dict[stat_obj.module_name] = stat_obj
    return True

  def _is_group(self, var):
    return isinstance(var, StatsGroup)

  def _is_var(self, var):
    return isinstance(var, StatsVariable)

  def _is_module(self, mod):
    return isinstance(mod, Stats)

  def _validate_var(self, name):
    if not self._validate_name(name):
      return False
    if name in self.stat_dict:
      if not self._is_var(self.stat_dict[name]):
        logging.warning('%s is not a stat variable', name)
        return False
      else:
        return True
    else:
      return self.register_variable(name)

  def _link_group(self, var, group):
    if group is None:
      return
    if group not in self.stat_dict:
      self.stat_dict[group] = StatsGroup()
    var.group = self.stat_dict[group]

  def add(self, name, val, group=None):
    if self._validate_var(name):
      self._link_group(self.stat_dict[name], group)
      self.stat_dict[name].add(val)

  def increment(self, name, group=None):
    self.add(name, 1, group)

  def decrement(self, name, group=None):
    self.add(name, -1, group)

  def set_print_method(self, print_method=print_var):
    self.print_var_method = print_method

  def _module_seperator(self, fd, prefix_space):
    fd.write('%s%s\n' % (' ' * prefix_space, '-' * PRINT_DASH_LENGTH))

  def _header(self, fd, prefix_space, module_name):
    if module_name:
      prefix_space -= 1
      fd.write('%s%s:\n' % (' ' * prefix_space, module_name))
      self._module_seperator(fd, prefix_space)

  def _footer(self, fd, prefix_space, module_name):
    if module_name:
      prefix_space -= 1
      self._module_seperator(fd, prefix_space)

  def write_stats(self, fd, timestamp=False, level=0):
    """Method to write out the stats."""

    if not self.stat_dict:
      return

    self._header(fd, level, self.module_name)

    if self.module_name is None or timestamp is True:
      ts = time.time()
      st = datetime.datetime.fromtimestamp(ts).strftime('%Y-%m-%d %H:%M:%S')
      fd.write('Time: ' + st + '\n')

    for name, value in self.stat_dict.iteritems():
      if self._is_group(value):
        continue
      elif self._is_var(value):
        self.print_var_method(fd, name, value, level)
      elif self._is_module(value):
        value.write_stats(fd, level=level+1)

    self._footer(fd, level, self.module_name)
