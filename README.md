# Iota Library

Weave is an open standard for secure device setup and message passing
which is described in detail on the
[Google Weave homepage](https://developers.google.com/weave/).

Iota is an implementation of the Weave protocol intended for use on
microcontroller scale devices.  The Iota codebase is open source and
distributed under Apache 2.0 license available in the
[LICENSE](/LICENSE) file.

The Iota effort is relatively new. The repository you see here is still in the
early stages of development and not yet suitable for production use. If that
doesn't scare you away, the [Getting Started](/docs/GETTING_STARTED.md) guide
can help you figure out how to build and use the Iota library.

*** note
Iota requires access to the Weave server as well as few tools that are only open
to Weave early access partners. If you don’t have access to
https://developers.google.com/weave and would like access, please contact your
Google business representative or fill out the **Request an Invite** form and
mention Iota in the *Please provide a brief description of the device(s) you
plan to build (or provide a link)* question - it can take a few weeks to get
access.
***

## Source Layout

### platform/

The [platform/](/platform/) directory contains platform specific
code. Under here you'll find directories for SoC makers and a special
[host device](/platform/host) which can be used to run Iota on a
Linux-based machine (including embedded Linux devices such as the
Raspberry Pi, BeagleBone, etc.).

Platform specific examples exist in the [examples/](/examples/)
directory within directories corresponding to the platform type.

### docs/

The [docs/](/docs/) directory contains Iota documentation. Start with
the [Getting Started](/docs/GETTING_STARTED.md) guide to get going.

### include/iota/

The [include/iota/](/include/iota/) directory contains the public Iota
headers.

### include/iota/provider/

The [include/iota/provider/](/include/iota/provider/) directory
contains the definition of the Iota HAL. Iota clients must provide an
implementation for each function defined in this directory.

### examples/

The [examples/](/examples/) directory contains a number of examples
organized by platform type. The
[examples/host/light/](/examples/host/light/) directory is a good
starting point for understanding how to using Iota in your
application. The light example runs natively on supported Linux
devices (such as a Raspberry Pi). Additional information is available
in the [Getting Started](/docs/GETTING_STARTED.md) guide.

### src/

The [src/](/src/) directory contains the source files for the Iota
library. Third party applications should not directly depend on header
or implementation files under this directory.

### third_party/

The [third_party/](/third_party/) directory contains external
dependencies that we'd rather not download at build time.

### integration_tests/

The [integration_tests/](/integration_tests/) directory contains
integration tests for the Linux host and various boards with the
Weave server.  The source for the binaries to run on the host or
board are contained here.  To run the integration tests via
'make integration_tests', these additional dependencies required by autotest
must be installed: python-numpy

### autotest/

The [autotest/](/autotest/) directory contains Autotest integration
tests and Iota-specific Autotest utilities.  This includes the test
scripts and used to exercise the Weave server and an Iota device
during an integration test.

## Contributing

See the [repository style guide](/docs/STYLE.md).
