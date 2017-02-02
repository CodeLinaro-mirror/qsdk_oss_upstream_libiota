# Libiota Production Guidelines

*   Follow instructions in section `Production Build` in the platform-specific
    READMEs to create a build for production devices.
*   The `firmware version` field within the Device Traits should start with your
    version number and end with 'libiota IOTA_VERSION_STRING' as shown in
    `examples/mw302/iota_dimmer_codelab/main.c`. This helps us track the libiota
    versions used by the firmware.
*   Ensure that CTS test cases pass for your device. Refer to your Google point
    of contact to get details about CTS requirements.
*   Turn on watchdog using platform sdk APIs.
*   We strongly recommend not modifying libiota code without talking to your
    Google point of contact.
