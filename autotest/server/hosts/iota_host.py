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

"""Host object for iota devices."""

from autotest_lib.server.hosts import connected_host


class IotaHost(connected_host.ConnectedHost):
    """IotaHost provides a host object for autotest test's to interact with."""

    def _initialize(self, hostname='localhost', *args, **dargs):
        """Initialize an IotaHost.

        @param hostname: Hostname of the TestStation.
        """
        super(IotaHost, self)._initialize(hostname=hostname, *args, **dargs)

        # Construct test_args dictionary
        self.test_args = {}
        if 'afe_host' in dargs:
          afe_host = dargs['afe_host']
          keys = ['platform', 'usb_port', 'binary_path', 'weave_client',
                  'wifi_ssid', 'wifi_pwd', 'instance_name', 'manifest_id']
          for k in keys:
            v = afe_host.attributes.get(k)
            if v:
              self.test_args[k] = v

        self.test_args['log_file'] = self.job.resultdir + '/iota-console.log'
        self.test_args['result_dir'] = self.job.resultdir


    def job_start(self):
        pass
