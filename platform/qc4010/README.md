## Prerequisites

-   Download and install tensilica tool chain version RE-2013.3
-   Download and install QCOM SDK bundle
-   Install a serial terminal for logs like minicom, putty or screen

**Note** The tensilica tool XOSD used for installing binaries to the QC4010 does
not work on Ubuntu 64 bit machines.

## QC SDK Environment Variables

In the following sections, the `QC_SDK_ROOT` refers to installed qcom sdk root
directory.

```
cd "$QC_SDK_ROOT/target"
source sdkenv.sh
```

## Iota Code Structure

In the following sections $LIBIOTA_ROOT_DIR refers to the root directory where
libiota code is installed.

In order to achieve c99 compliance, libiota port for QC 4010 overrides the
compiler definitions for some integer types. This is achieved by adding the
directory `$LIBIOTA_ROOT_DIR/platform/qc4010/system` to the includes path in the
makefile.

## Compile Iota samples

```
cd "$LIBIOTA_ROOT_DIR/examples/qc4010/sanity"
make
```

The binaries are created in `$QC_SDK_ROOT/target/image/` directory.

## Installation

Follow instructions in QC 4010 SDK user guide to convert the output image to raw
binary format and to install it on the device.

## Logs using Minicom

For logs, launch minicom in setup mode.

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
