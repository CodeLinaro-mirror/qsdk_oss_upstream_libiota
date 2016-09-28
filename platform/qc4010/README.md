## Prerequisites

-   Download and install tensilica tool chain version RE-2013.3
-   Download and install QCOM SDK 2.0 bundle version 00048.1
-   Install a serial terminal for logs like minicom, putty or screen
-   Review QC SDK Release Notes
    (80-ya116-4_b_i-wsr_4_1_cs_hostless_sdk_release_notes_non-nda.pdf)
-   Review [mw302 codelabs](/platform/mw302/CODELAB.md) to get an understanding
    of tools and schemas.

## Tensilica Compiler Tool Chain

Refer to QC SDK release notes for setting up the toolchain to compile libiota
code and to install images onto the QC 4010 board.

## QC SDK Environment Variables

`QC_SDK_ROOT` refers to installed qcom sdk root directory. Set up appropriate
environment variables by executing the following shell script.

```
cd "$QC_SDK_ROOT/target"
source sdkenv.sh
```

## QC4010 libiota Source Layout

$LIBIOTA_ROOT_DIR refers to the root directory where libiota code is installed.
Refer to [toplevel README](/README.md) for overall code layout.

### $LIBIOTA_ROOT_DIR/platform/qc4010/

This directory contains QC4010 platform specific code.

#### $LIBIOTA_ROOT_DIR/platform/qc4010/system/

In order to achieve c99 compliance, libiota port for QC 4010 overrides the
compiler definitions for some integer types. This is achieved by adding the
directory $LIBIOTA_ROOT_DIR/platform/qc4010/system to the includes path in the
makefile and having the overrides in this directory.

### $LIBIOTA_ROOT_DIR/examples/qc4010/common/

This directory contains common code required for any application on the qc4010
platform and ties the main entry point with iota daemon.

### $LIBIOTA_ROOT_DIR/examples/qc4010/light/

This directory contains a simple iota light example.

## Create API keys

Before building, [API keys](/docs/API_KEYS.md) must be created,
and your environment should be set up as outlined in the document.

## Compile Iota Samples

This sample acts as a simple light device with support for on/off commands from
the server.

Ensure that tensilica compiler tools xt-xcc and xt-ar are added to the path
environment variable.

```
cd "$LIBIOTA_ROOT_DIR/examples/qc4010/light"
make clean && make -j8
```

The binary is created in `$QC_SDK_ROOT/target/image/` directory with the name
iota_light.out.

## Installation

Follow instructions in QC 4010 SDK release notes to convert the output image to
raw binary format using qonstruct tool and to install it on the device using
xt-ocd/gdb.

You need a JTAG device to install an image onto a QC board. Refer to
documentation from Qualcomm about connecting up a JTAG device.

## Command Prompt and Logs

For logs, launch minicom (or any other serial terminal) in setup mode.

```
minicom -s
```

Change the settings as follows

```
  | A - Serial Device : */dev/ttyUSB1*
  | B – Lockfile Location : /var/lock
  | C - Callin Program :
  | D - Callout Program :
  | E - Bps/Par/Bits : 115200 8N1
  | F – Hardware Flow Control : No
  | G – Software Flow Control : No
```

## Executing iota_light example

### Boot up the board

When the board boots up with iota_light example image, you will see the
following logs on the serial prompt window

```
[dev_framework.c:165] Iota dev framework initialized
[daemon.c:165] Daemon queue created
[daemon.c:180] Byte pool created
[daemon.c:189] 32768 Bytes allocated for stack
[daemon.c:200] Daemon thread created
[daemon.c:121] Daemon thread started
[iota_light.c:66] Inside create_daemon_
[iota_light.c:35]  _
[iota_light.c:36] (0)
[iota_light.c:37]  =
[W weave.c:66] Failed to load settings: 110
[daemon.c:284] Daemon disconnected
[daemon.c:131] Running iota_daemon, registration=0, is_connected=0
[daemon.c:133] Daemon not connected, try iota-connect
[daemon.c:95] Waiting for next job
[daemon.c:207] Console thread returning from daemon create and run
```

### Connect to Wifi

On the serial terminal command prompt window type the following command to
connect to an open wifi network.

```
iota-connect <SSID>
```

In a few seconds the following logs can be seen indicating that the iota_light
device is connected to wifi.

**Note** that only open networks with no password are supported.

```
[dev_framework.c:120] connecting to : <SSID>
[dev_framework.c:82] Acquiring DHCP IP address
_dhc_setip Got IP address x.x.x.x
[dev_framework.c:61] Acquired dhcp
[dev_framework.c:65] Starting SNTP client
[daemon.c:284] Daemon connected
```

### Register as a Weave device

To register the device, you must generate a registration ticket, using the
mechanism in the [GETTING STARTED](/docs/GETTING_STARTED.md) document.

Then, in the shell, use:

```
iota-register $TICKET
```

Once registration is successful, you can see the device listed on Weave
Developer Console and can send on/off commands to it.

When a `on` command is processed by the device, you will see the following logs
on the serial terminal.

```
[iota_light.c:35]  _
[iota_light.c:36] (1)
[iota_light.c:37]  =
```

## Increasing Maximum Concurrent Connections

The platform code will use a maximum of two concurrent connections at any given
time. This may introduce minor delay as pending connections wait for existing
connections to close. You can increase this limit by building as follows: `make
clean && make EXTRA_COMMON_FLAGS="-DQC_IOTA_MAX_CONCURRENT_CONNECTIONS=3"`. This
will speed up the weave protocol, but will leave only one available http client
for non-libiota connections, and will take an additional 75K more heap space.

## Missing Features

*   Only the following authentication schemes: WPA2 w/PSK, WPA w/PSK, WEP and
    following encryption schemes: AES, TKIP are supported for a secured AP.
