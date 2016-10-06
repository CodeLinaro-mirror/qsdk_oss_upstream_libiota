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

import common
from autotest_lib.client.common_lib import error
from autotest_lib.server import test
from autotest_lib.utils import linux_host_utils

class host_Light(test.test):
    """Runs the Linux host version of the light integration test."""
    version = 1


    def run_once(self, host=None):
        """Exercise the light example schema on a Linux host.

        @param host: host object representing the device under test.
        """
        if host is None:
            raise error.TestFail('host_Light test executed without a host')
        self.host = host

        if not linux_host_utils.sample_linux_host_util(self.host):
            raise error.TestFail('Sample library call unsuccessful')

        raise error.TestFail('Test not implemented')
