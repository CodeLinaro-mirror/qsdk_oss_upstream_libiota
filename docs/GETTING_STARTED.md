# Getting Started with Iota

This guide walks through the process of building Iota and its
dependencies, running Iota in `host mode`, flashing an Iota program on
a device, sending commands to the device, and customizing the program
to extend its functionality.

Guides for working with specific platforms can be found in the
respective platform directories:

* [Marvell mw300](/platform/mw302/README.md)

## Prerequisites

Iota is designed to be portable to a variety of systems. Host mode is
meant to run on Linux or other UNIX systems.

To build the `host device` for a Linux system, you will need to
install the curl library with openssl support. On a Debian/Ubuntu
computer you can run the following command:

```
sudo apt-get install libcurl4-openssl-dev
```

(Recommended) to build and run the unit tests on the host system, you
will need to install the Google perftools library:

```
sudo apt-get install libgoogle-perftools-dev
```

(Optional) should you need to regenerate the traits code
(`src/trait/gen` and `include/iota/trait/gen`), you will need the
jinja library for python:

```
sudo apt-get install python-jinja2
```

# Checking out the code

Start by checking out a copy of the Iota library from
https://weave.googlesource.com/weave/libiota

```
$ git clone https://weave.googlesource.com/weave/libiota
```

Additionally, if you plan on regenerating the traits (not normally
required), you will need to checkout the weave-scheme source:

```
$ git clone https://weave.googlesource.com/weave/schema
```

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

# Building the light example for the host device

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

*   Install the
    [python-googleapi](https://developers.google.com/api-client-library/python/start/installation)
*   Get the
    [weave_client](https://developers.google.com/weave/v1/dev-guides/devtools/).
*   [Add an account](https://developers.google.com/weave/v1/dev-guides/devtools/weave_client#adding_a_new_account),
*   Get a registration ticket: `./weave_client.sh device -n`

Which results in:

```
Ticket ID: xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
User email: youraccount@gmail.com
Created on: 2016-04-25 07:52:55
Expires on: 2016-04-25 07:56:55
```

Finally run:

```
./out/host/examples/light/light -r xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
```

As part of the device registration process, the host library writes the settings
to `~/.iota/light/settings`. Once successfully registered, the `-r` parameter is
no longer needed.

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
