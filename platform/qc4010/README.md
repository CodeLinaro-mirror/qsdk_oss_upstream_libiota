## Prerequisites

-   Download and install tensilica tool chain version RE-2013.3
-   Download and install Qualcomm SDK 2.0 firmware version >= 5.0.0.64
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

Before building, [API keys](/docs/API_KEYS.md) must be created, and your
environment should be set up as outlined in the document.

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

## Create a Flash Image

The qonstruct tool converts the .out file to a flash image that can be installed
to the device. Change the qonstruct config file, usually located at
`$QC_SDK_ROOT/target/tools/tunable/tunable_input.txt` to increase the httpc body
size to 8192 bytes. After this change the configuration parameter in the config
file should look like `HTTPC_BODY_MAXLEN 8192`.

Follow instructions in QC 4010 SDK release notes about how to use the qonstruct
tool.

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
CLI:
shell> Free Mem:        444280  Iota dev framework initialized
[(0.0)I daemon.c:242] 32768 Bytes allocated for daemon stack
[(0.0)I daemon.c:173] Daemon thread started
[(0.0)I iota_light.c:190] Inside create_daemon_
[(0.0)I iota_light.c:76] Bright: |*****     |
[(0.0)I iota_light.c:50]  _
[(0.0)I iota_light.c:52] (0)
[(0.0)I iota_light.c:53]  =
[(0.0)I iota_light.c:56] turning light off
[(9428000.110)I daemon.c:314] Daemon queue created
[(9428000.110)W qc_storage.c:42] dataset:65536 not found error code:10
[(9428000.111)I daemon.c:321] Iota Daemon created, version: 1.0.0-beta-8
[(9428000.112)W qc_storage.c:42] dataset:65539 not found error code:10
[(9428000.112)I daemon.c:388] Daemon disconnected
[(9428000.113)I daemon.c:191] Running iota_daemon, registration=0, is_connected=0
[(9428000.113)W qc_storage.c:42] dataset:131173 not found error code:10
[(9428000.114)W daemon.c:193] Daemon not connected, try iota-connect
[(9428000.114)W dev_framework.c:442] Previous wifi configuration not present
[(9428000.115)I daemon.c:118] Starting job execution
```

### Connect to Wifi

On the serial terminal command prompt window type the following command to
connect to an open wifi network.

```
iota-connect <SSID> [<optional-password>]
```

In a few seconds the following logs can be seen indicating that the iota_light
device is connected to wifi.

```
[(9428000.444)I dev_framework.c:223] Found AP with ssid: <SSID>, rssi: 27
[(9428000.452)I dev_framework.c:288] connecting to : <SSID>
[(9428000.676)I dev_framework.c:151] Acquiring DHCP IP address
[(9428000.677)I dev_framework.c:461] Saving connection info
[(9428000.680)I qc_storage.c:102] Data stored to dataset:131173
_dhc_setip Got IP address x.x.x.x
[(9428000.856)I dev_framework.c:93] Acquired dhcp
[(9428000.857)I dev_framework.c:98] Starting SNTP client
[(9428000.857)I dev_framework.c:101] Waiting for time sync
 . . . .host found via DNS (x.x.x.x)
 .
[(5709630.978)I dev_framework.c:107] Time acquired 1475709630
[(5709630.979)I daemon.c:388] Daemon connected
[(5709635.710)I daemon.c:118] Starting job execution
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
[(5709724.400)I iota_light.c:50]  _
[(5709724.401)I iota_light.c:52] (1)
[(5709724.401)I iota_light.c:53]  =
[(5709724.401)I iota_light.c:56] turning light on
```

## Increasing Maximum Concurrent Connections

The platform code will use a maximum of two concurrent connections at any given
time. This may introduce minor delay as pending connections wait for existing
connections to close. You can increase this limit by building as follows: `make
clean && make EXTRA_COMMON_FLAGS="-DQC_IOTA_MAX_CONCURRENT_CONNECTIONS=3"`. This
will speed up the weave protocol, but will leave only one available http client
for non-libiota connections, and will take an additional 75K more heap space.

## Known Issues

*   Only the following authentication schemes: WPA2 w/PSK, WPA w/PSK, WEP and
    following encryption schemes: AES, TKIP are supported for a secured AP.
