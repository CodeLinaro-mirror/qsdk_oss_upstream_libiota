## Prerequisites

-   [Install ARM GCC 4-9-2014q4]
    (https://launchpad.net/gcc-arm-embedded/4.9/4.9-2014-q4-major)
-   Download the MW 302 SDK source bundle
-   Install a serial terminal for logs like minicom, putty or screen

**Note**

-   No need to install openOCD as it comes bundled with the MW SDK
-   Currently the SDK requires a specific version of GCC ARM compiler as
    mentioned above. The latest version does not work.

## Environment Setup

In the following sections, the `MARVELL_SDK_ROOT` refers to installed marvell
root directory the parent of the 'sdk' directory, e.g., ~/Downloads/weavesdk_bundle-1.0.10.

### Add ARM GCC to PATH

```
  export PATH="<path to ARM GCC>/bin:$PATH"
```

### Allow installation of images over FTDI without root permissions.

```
  cd "$MARVELL_SDK_ROOT"
  ./sdk/tools/bin/perm_fix.sh
```

## Code Setup

### Create a symbolic link of libiota within the marvell SDK

```
  ln -sf <path to libiota> "$MARVELL_SDK_ROOT/sdk"
```

### Add libiota code path to the make file

Add the `sdk/libiota/platform/mw302` subdirectory to the `subdir-y` variable
in `$MARVELL_SDK_ROOT/Makefile`.  The change in the Makefile should show as
follows:

```
  git diff "$MARVELL_SDK_ROOT/Makefile"
  diff --git a/wmsdk_bundle-3.3.33/Makefile b/wmsdk_bundle-3.3.33/Makefile
  index 841f593..2427da7 100644
  --- a/wmsdk_bundle-3.3.33/Makefile
  +++ b/wmsdk_bundle-3.3.33/Makefile
  @@ -66,6 +66,7 @@ subdir-y += sdk/external/arrayent
  subdir-y += sdk/external/evrythng
  subdir-y += sdk/external/aws_iot
  subdir-y += sdk/external/libxively
  +subdir-y += sdk/libiota/platform/mw302
```

### Turn on http client encryption

```
cd "$MARVELL_SDK_ROOT"
echo CONFIG_ENABLE_HTTPC_SECURE=y >> sdk/config/mw300_defconfig
make mw300_defconfig
```

## Compilation

### Compile the SDK

```
  cd "$MARVELL_SDK_ROOT"
  make
```

### Compile iota samples

```
  cd "$MARVELL_SDK_ROOT"
  make APP=sdk/libiota/examples/mw302/iota_samples.mk
```

**Note** that the binaries are created in `bin/mw300_defconfig/mw300_rd/`
directory.

## Installation

### One time installation of layout and secondary boot image

```
  ./sdk/tools/OpenOCD/flashprog.py \
    -l sdk/libiota/examples/mw302/common/layout.txt \
    --boot2 bin/mw300_defconfig/mw300_rd/boot2.bin \
    --wififw wifi-firmware/mw30x/mw30x_uapsta_14.76.36.p84.bin.xz
```

### Install example binary

```
  ./sdk/tools/OpenOCD/flashprog.py --mcufw bin/mw300_defconfig/mw300_rd/iota_light.bin
```

After installation is complete, you can manually press the reset button.  To
automatically reset the device after programming, use:

```
  ./sdk/tools/OpenOCD/flashprog.py --mcufw bin/mw300_defconfig/mw300_rd/iota_light.bin -r
```


**Note** that you have to connect the JTAG UART port (not the micro USB port) on
the dev kit to the host machine.

### Logs

You can use any serial input terminal for logs.

#### Minicom

Launch minicom in setup mode.

```
minicom -s
```

Change the settings as follows

```
  | A - Serial Device : /dev/ttyUSB1
  | B – Lockfile Location : /var/lock
  | C - Callin Program :
  | D - Callout Program :
  | E - Bps/Par/Bits : 115200 8N1
  | F – Hardware Flow Control : No
  | G – Software Flow Control : No
```

### Registration and Connecting

libiota does not manage provisioning.  For the demo applications, you must
reconnect the device manually.  To connect, use the serial shell:

```
iota-connect $YOUR_SSID
```

To register the device, you must generate a registration ticket, using the
mechanism in the [toplevel README](../../README.md).

Then, in the shell, use:

```
iota-register $TICKET
```

### Debugging

```
arm-none-eabi-gdb --command=sdk/tools/OpenOCD/gdbinit
> debug
> file bin/mw300_defconfig/mw300_rd/iota_light.axf
> break ...
> continue
```
