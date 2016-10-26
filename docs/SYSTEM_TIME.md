# System Time Requirements for libiota

libiota depends on relatively accurate time for SSL connections to Google
servers. It is the responsibility of the application developers to provide a
mechanism to manage and update system time. Based on platform support, this can
be achieved by using Bluetooth Current Time Service, SNTP Client or other
mechanism.

## Host

The libiota examples for host assumes that time is already synchronized during
bootup of the device. If this is not true for your platform, explicit system
time acquisition must be performed before setting the Wifi Connection State on
the daemon using the API `host_iota_daemon_set_connected`.

## QC4010

QC4010 provides an SNTP client implementation which synchronizes time with
pool.ntp.org. Please refer to `examples/qc4010/framework/dev_framework.c` for an
example of how to turn on sntp client. Time acquisition must be complete before
setting the Wifi connection state on the daemon using the API
`qc_iota_daemon_set_connected`.

## MW302

MW302 does not have any inbuilt SNTP client API support. But you can refer to
`$WM_SDK_ROOT/sample_apps/net_demo/ntpc_demo/` for a mechanism to sync time from
a network time server.

The MW iota examples currently set the BUILD_TIME as the system time, but this
is just a stop gap workaround to enable testing of libiota and should not be
used in production devices.
