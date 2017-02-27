# Getting Started with Iota

This guide walks through the process of building Iota and its
dependencies, running Iota in `host mode`, flashing an Iota program on
a device, sending commands to the device, and customizing the program
to extend its functionality.

Guides for working with specific platforms can be found in the
respective platform directories:

* [Marvell mw302](/platform/mw302/README.md)
* [Qualcomm qc4010](/platform/qc4010/README.md)
* [Posix Host](/platform/host/README.md)

## Prerequisites

Iota is designed to be portable to a variety of systems. Host mode is
meant to run on Linux or other POSIX systems.

Install the following required libraries:

```
sudo apt-get install pkg-config libssl-dev
```

You will also need to install the cURL library with OpenSSL support, and should
refer to the [UPDATING_CURL](/docs/UPDATING_CURL.md) document for an appropriate
configuration and build procedure. Building from source is required, as the
latest cURL has critical bug fixes required to make libiota production-ready. If
you want to delay building from source, you can alternatively run:

```
sudo apt-get install libcurl4-openssl-dev
```

This will link the version of cURL installed on your system, but will produce a
warning message in the build output, requesting you to update cURL. You can
later follow the instructions in the document to link the latest version.

(Recommended) to build and run the unit tests on the host system, you
will need to install the Google perftools library:

```
sudo apt-get install libgoogle-perftools-dev
```

(Optional) should you need to regenerate the traits code
(`src/schema/` and `include/iota/schema`), you will need the
jinja library for python:

```
sudo apt-get install python-jinja2
```

# Check out the code

Start by checking out a copy of the Iota library from
https://weave.googlesource.com/weave/libiota

```
$ git clone https://weave.googlesource.com/weave/libiota
```

Additionally, if you plan on regenerating the traits (not normally
required), you will need to checkout the weave-schema source:

```
$ git clone https://weave.googlesource.com/weave/schema
```

# Create API keys

Before building, [API keys](/docs/API_KEYS.md) must be created,
and your environment should be set up as outlined in the document.

# Build the core library

The core library for the host platform will be built in a single step.
Configuration is not normally necessary.

```
cd libiota
make -j lib
```

Note:

*  the -j make parameter while optional, speeds up the build process
considerably

*  the default build target will build both the base library and the
tests (but not run them).

# Run the tests

Run the tests from the root with `make test`, or explore the
[tests/](/tests/) subdirectory. Individual tests can be run by
specifying a test filter.  For example,

```
make test TEST_FLAGS="--gtest_filter=JsonParserTest:DeviceTest.StateVersion"
```

will execute all of the JsonParserTest tests as well as the
DeviceTest.StateVersion test.

# Build the light example for the host device

The light example, builds a `host mode` device which can be executed
on the host workstation (or most any device running Linux with the
curl library).

First, build the light example for the host device:

```
make -C examples/host/light
```

# Register a device for development

In order to receive commands, all devices must be registered with the
Weave server. The `host mode` light example accepts a token as a
command line argument which it will then use to authenticate and
identify itself to the Weave server.  During the development phase,
the Weave Python Client can be used to generate tokens.

*   Get the
    [weave_companion_client](https://developers.google.com/weave/guides/apps-tools/cli-tool)
*   [Add an account](https://developers.google.com/weave/guides/apps-tools/cli-tool#add_a_new_account)
*   Get a registration ticket: `./weave_companion_client.sh device -n -m <manifest-id>`

Which results in:

```
Provision ID: x-xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
Device Name: devices/x-xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
Expires on: 2016-04-25 07:56:55
```

Finally run:

```
mkdir -p ~/.iota -m 0700
./out/host/examples/light/light -r xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
```

Note that the `~/.iota` directory is where all the state information for any iota
device is maintained and the directory needs to be created only once.

This command will register the device and then continue listening to commands
from the server as well as notifications from GCM.

As part of the device registration process, the host library writes the settings
to `~/.iota/light/settings`. Once successfully registered, the `-r` parameter is
no longer needed and host mode light example can be started simply by running:

```
./out/host/examples/light/light
```

Note that `-r` parameter should not be used on an already registered device.
If you want to cleanup the registration information for this device, stop the
light example and remove the `~/.iota/light/` directory and then you can
re-register the device with a new registration ticket.

# Send commands to the device

## Send commands from the Weave Developer Console

You can send commands and check the state of your device from the Weave
Developer Console.

*   Make sure the light example is running
*   Log into the [Weave developer console](https://iot.google.com/console)
using the same email used to register the device.
*   Select the *Your devices* tab.
*   Select the new device you created.
*   Click *onOff.setConfig* and set the state to either *on* or *off* then click
    *Run Command*
*   The light example should reflect the new state as log message in the light
    output
*   Click the *brightness.setConfig* and set the brightness to a value between 0
    and 1 then click *Run Command*
*   The light example should once again reflect the new state as log message in
    the light output

In both cases, the state will also be updated in the developer console quickly
after having sent the command.

## Send commands using weave_companion_client.sh

With the light host device example continuing to run, start a new terminal to
run the following commands.

*   Get the id of your device using
```
./weave_companion_client.sh device --list
...XXXXXX  HAL                   LIGHT     2016-05-23 17:35:44  Offline
```

*   Send an *onOff.setConfig* command with the *state* set to *on* or
    *off*.  (Replace *XXXXXX* with the device id listed above).

```
./weave_companion_client.sh command -d XXXXXX -n powerSwitch/onOff.setConfig state=on
./weave_companion_client.sh command -d XXXXXX -n powerSwitch/onOff.setConfig state=off
```

*   Send an *brightness.setConfig* command with the *brightness* set to a value
between 0 and 1

```
./weave_companion_client.sh command -d XXXXXX -n dimmer/brightness.setConfig brightness=0.33
```

The light example console should show something similar to the following:
```
[(8208470.268)I light_traits.c:35] turning light on
[(8208470.268)I light_traits.c:49] Brightness: 50
[(8208470.268)I light_traits.c:99] ColorMode: colorXy
[(8208470.268)I light_traits.c:68] ColorXy * 100: (31,32)
[(8208470.268)I light_traits.c:83] ColorTemp: 370
```

*** note
The host device example output can be cleaned up by turning off logging in the
main library:

```
make clean
make -j EXTRA_COMMON_FLAGS="-DIOTA_LOG_LEVEL=IOTA_LOG_LEVEL_NONE"
make -j -C examples/host/light
./out/host/examples/light/light
```

***

# Register a device in a product

In a production environment, the wifi configuration and device provisioning are
managed by a device manufacturer's provisioning application.  Once a device has
been provisioned, it must be registered with the Google Weave services to
receive Weave commands.  The registration process is initiated by the user via
the provisioning application.  The steps are:

1. User initiates provisioning process, resulting in a new registration ticket.
2. Provisioning application securely transmits the ticket to the device.
3. Device application code invokes the daemon registration call (e.g.
   host_iota_daemon_register or mw_iota_daemon_register).
4. If the registration process returns kIotaStatusSuccess, the registration was
   successful.  If not, the user should be alerted in the provisioning
   application with an error message and allow for retry with a new registration
   ticket.

# Cross-compiling

In order to cross-compile, all you need to configure is `CROSS_COMPILE`. So if
you have a toolchain in a path like `/opt/vendor/bin/arm-linux-gcc`, do:

```
make CROSS_COMPILE=/opt/vendor/bin/arm-linux-
```

All the individual programs are available under the standard names like `CC` and
`CXX` too for more unusual setups.

## Cross-testing

The build supports using qemu to run non-native tests.

This will run armv7 tests through qemu:

```
make cross-arm test
```
