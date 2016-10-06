# 2016-10-05, 1.0.0-beta-8

Please read through these release notes carefully before upgrading from a
previous version of libiota.

We've made lots of changes in this release, some of which will require changes
to client code. See the [Required changes to third party
code](#Required-changes-to-third-party-code) section for the details.

It's our intention to keep the breaking changes close to zero from here until
the first 1.0.0 release candidate. Thank you for your patience while we finalize
the libiota API.

## Dependency changes

We've made the following changes to code that libiota depends on:

*   MW302 Now requires Marvell SDK version >= 3.5.22.

    We now depend on SSL Feature Pack 5 from the latest Marvell SDK.
    Additionaly, 3.5.22 fixes a critical bug in SSL hostname verification.
    Please contact your Marvell representative for the latest SDK.

*   QCA4010 now requires Qualcomm SDK 2.0, firmware version >= 5.0.0.57. The
    latest Qualcomm SDK and firmware fix a number of critical bugs related to
    running Iota on this SoC. Please contact your Qualcomm representative for
    the latest SDK and firmware.

*   The "host" platform now strongly suggests libcurl version >= 7.50.3.

    We discovered problems in libcurl 7.35.0, which would cause Linux based
    devices to stop working after a few days. This problem is resolved by
    upgrading libcurl. See [docs/UPDATING_CURL.md](docs/UPDATING_CURL.md) for
    more information.

    You can continue to use an older version of curl for short term testing
    purposes, but should upgrade if you plan to ship a product based on our curl
    HTTP provider implementation.

## Changes in libiota

*   Added [iota/version.h](/include/iota/version.h).

    Third party code can include this file and use the macros it defines in
    order to read the current version of libiota. Our examples use this to
    report the current libiota version as part of the firmware version in the
    device trait.

*   Added ability to destroy the iota daemon.

    On platforms with CLI interfaces (MW302 and QCA4010), we have added the
    `iota-daemon-destroy` and `iota-daemon-create` commands, which can be used
    to stop and start the daemon. When the deamon is stopped, all dynamic
    resources used by Iota will be returned to the system.

    The "host" implementation also supports daemon stop/start, but has no
    command line interface to exercise it.

    See the platform specific daemon implementations for the details.

*   We've reordered some HTTP transactions in order to improve response times.

*   Iota logging macros are now part of the public interface.

    We've promoted our logging code to be part of the public Iota API, and
    updated our sample code and codelabs to use it. Applications can now include
    [iota/log.h](/include/iota/log.h) to get access to the `IOTA_LOG_...` set of
    macros.

    This makes it easier for us to standardize logging across our platform
    samples, and means that third parties don't need to reinvent logging if they
    don't want to.

*   Log messages now include a timestamp that contains the last 7 digits of
    unix time followed by a dot, followed by 3 digits of milliseconds since the
    last tick.
    
*   Applications can now post a callback to be invoked in the context of the
    daemon thread.

    Before this change there was no threadsafe way to change the state of a
    trait outside of the context of a `SetConfig` command handler. Now third
    party applications can pass a callback function to
    `host_iota_daemon_queue_application_job`,
    `mw_iota_daemon_queue_application_job`, or
    `qc_iota_daemon_queue_application_job`. The callback will be invoked on the
    daemon thread, where it's safe to modify the state of the device.

*   Example code can now register CLI commands on platforms that have a CLI
    (mw302 and qca4010).

    Our light examples use this to register an `iota-update-power-switch`
    command, which can be used to change the state of the light's power switch
    from the command line interface. These examples make use of the new
    `*_iota_daemon_queue_application_job` functions to post the job to the
    daemon thread.

*   We've removed the hardcoded OAuth credentials from our examples.

    We now expect the developer to set an environment variable which points to a
    header file that defines the OAuth credential strings. This header file
    should be kept out of your source tree.

    See [docs/API_KEYS.md](/docs/API_KEYS.md) for more information.

*   Verified TLS on all platforms.

    We've tested all supported platforms against
    [nogotofail](https://security.googleblog.com/2014/11/introducing-nogotofaila-network-traffic.html)
    and addressed the bugs it uncovered. Please ensure you're using the
    recommended versions of our dependencies so that your devices are safe.

    Be advised that Qualcomm firmware version 5.0.0.57 has some known issues
    with TLS handshake failure handling. They have been addressed in an upcoming
    5.0.0.60 version of the firmware, which is not yet generally available.

*   Move user_data parameter from trait/interface creation to callback
    registration.

    We moved the `void* user_data` parameter from interface (and trait) creation
    functions over to callback registration. This makes it possible to use a
    newly created interface object as user data.

    Our examples and code labs have been updated to match.

*   Generated trait and interface headers have been moved from
    `include/iota/trait/gen` to
    [`iota/schema/traits`](/include/iota/schema/traits) and
    [`iota/schema/interfaces`](/include/iota/schema/interfaces).

    This makes it easier to distinguish generated traits from generated
    interfaces.

*   The plain C struct based mechanism of passing trait data such as state and
    command parameters has been replaced by map-like objects.

    The structures used to represent command parameters, results, and trait
    state are completely different. Previously you could directly access
    parameters as memebers of a struct, such as:

    ```c
    static my_dimmer_setconfig_handler(
      GoogBrightness* self,
      GoogBrightness_SetConfig_Params* params,
      GoogBrightness_SetConfig_Results* results,
      GoogBrightness_Errors* error) {

      float target_brightness = params->brightness;
      ...
    }
    ```

    Now these members must be accessed using the `IOTA_MAP_*` macros defined in
    [iota/map.h](/include/iota/map.h), as in:

    ```c
    static my_dimmer_setconfig_handler(
      GoogBrightness* self,
      GoogBrightness_SetConfig_Params* params,
      GoogBrightness_SetConfig_Results* results,
      GoogBrightness_Errors* error) {

      if (IOTA_MAP_HAS(params, brightness)) {
        float target_brightness = IOTA_MAP_GET(params, brightness);
        ...
      }
    }
    ```

    Similarly, changing device state used to require that you get a copy of the
    current device state, change portions of the copy, and resubmit it as the
    new state. State changes used to look like:

    ```c
    GoogDevice_State* device_state = GoogDevice_get_state(my_device);
    strncpy(device_state->name, "foo", 3);
    GoogDevice_set_state(my_device, device_state);
    ```

    Now they look like:

    ```c
    GoogDevice_State* device_state = GoogDevice_get_state(my_device);
    IOTA_MAP_SET(device_state, name, "foo");
    ```

    This makes it possible to fully represent the presence or absence of state
    and parameter fields, as required by the Google Weave Schema.

    Please see our updated examples and codelabs, and the comments in
    [iota/map.h](/include/iota/map.h) for more information.

## Suggested changes to third party code

*   Move OAuth credentials out of tree.

    We suggest that you update your device code to get its OAuth credentials
    from a location outside of your source tree, similar to our latest example
    code.

*   Use generated interface code.

    Our previous release, libiota-1.0.0-beta-7 introduced generated device
    interface code. We updated our examples to use it, but did not include
    release notes about it at the time.

    We suggest that you use this generated device code to define your device as
    it ensures that your device definition is correct.

    Please consult our examples for usage of `GoogLightDevice_create`, and
    `iota_device_create_from_interface` for more information. Note that each of
    our supported device kinds now has a generated interface file:

    *   [include/iota/schema/interfaces/goog_light_device.h](include/iota/schema/interfaces/goog_light_device.h)
    *   [include/iota/schema/interfaces/goog_outlet_device.h](include/iota/schema/interfaces/goog_outlet_device.h)
    *   [include/iota/schema/interfaces/goog_wall_switch_device.h](include/iota/schema/interfaces/goog_wall_switch_device.h)
    *   [include/iota/schema/interfaces/goog_hvac_controller_device.h](include/iota/schema/interfaces/goog_hvac_controller_device.h)

## Required changes to third party code

*   Change paths to generated trait and interface headers.

    As mentioned previously, we've moved our generated trait and interface
    headers to [`iota/schema/traits`](/include/iota/schema/traits) and
    [`iota/schema/interfaces`](/include/iota/schema/interfaces). You will need
    to update your `#include`s to match.

*   Change state and parameter handling code to use `IOTA_MAP_*` macros in place
    of direct struct manipulation.

    As mentioned previously, the definitions of trait state and command
    parameters have changed significantly. You will need to update your code to
    use the `IOTA_MAP_*` macros in place of direct struct manipulation.

*   Ensure that any state changes happen on the daemon thread.

    Command callbacks are already invoked in the daemon thread, but if your
    application accepts inputs from elsewhere (such as a physical button), make
    sure to make use of `host_iota_daemon_queue_application_job`,
    `mw_iota_daemon_queue_application_job`, or
    `qc_iota_daemon_queue_application_job`. These functions accept a callback
    which will be invoked on the daemon thread. Once on the daemon thread, you
    can safely modify the state of the device.

## Known issues

*   Qualcomm firmware 5.0.0.57 has known issues dealing with TLS handshake
    failures. These are addressed in 5.0.0.60, which is not yet generally
    available.

*   Qualcomm firmware 5.0.0.57 is not able to send an HTTP request larger than
    roughly 1.7k. This causes device registration to fail for light devices
    which support all optional components (brightness, colorTemp, and colorXy),
    and most hvac controller configurations. We expect the next firmware version
    to accommodate larger request payloads. This issue does not affect the
    "host" or MW302 platforms.

*   Only one instance of the host light example can run per machine. This
    is due to some file name assumptions. We expect to address this issue in the
    next release.
