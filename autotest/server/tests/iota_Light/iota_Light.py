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
from autotest_lib.utils import test_context

class iota_Light(test.test):
    """Runs the light integration test."""
    version = 1


    def run_once(self, host=None):
        """Exercise the light example schema on an iota device.

        @param host: host object representing the device under test.
        """
        if host is None:
            raise error.TestFail('iota_Light test executed without a host')
        self.host = host

        tctxt = self.host.tctxt
        if tctxt is None:
            raise error.TestFail('test context is not initialized for the host object.')

        tctxt.connect_to_wifi()
        device_id = tctxt.register()

        # Sample test
        cmd = test_context.weave_cmd_arg_constructor('onOff', 'state', 'on')
        if tctxt.weave_client_send_and_expect(cmd, [r'\[.*\] turning light on']) is False:
            raise error.TestFail('Turning light on test failed')
