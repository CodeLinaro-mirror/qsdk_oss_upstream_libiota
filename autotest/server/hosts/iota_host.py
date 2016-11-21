# Copyright (c) 2016 The Chromium OS Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

import common

from autotest_lib.server.hosts import connected_host


class IotaHost(connected_host.ConnectedHost):

    def _initialize(self, hostname='localhost', *args, **dargs):
        """Initialize an IotaHost.

        @param hostname: Hostname of the TestStation.
        """
        super(IotaHost, self)._initialize(hostname=hostname, *args, **dargs)


    def job_start(self):
        pass
