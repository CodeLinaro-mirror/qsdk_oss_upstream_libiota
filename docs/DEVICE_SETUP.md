# Device setup

This document gives an overview of how Iota expects device setup to work.

## Networking

The device must have an internet connection in order to use the Iota library.
It's up to the device maker to provide a mechanism to provision the network
connection.

We use some shortcuts in our sample code. For the Linux-based sample devices we
assume that the host machine already has a network connection. For the
MW302 and QC4010 samples, we add an `iota-connect` command to the serial console
which can be used to select a WiFi AP and provide credentials.

In a production device, it's up to the manufacturer to provide a better way to
configure the network. This will most likely take the form of a mobile
application that provisions the device via a Soft AP, Bluetooth, Bluetooth Low
Energy, or other transport.

## System Time

The Iota library requires relatively accurate system time for seccure http
connections. Refer to [docs/SYSTEM_TIME](/docs/SYSTEM_TIME.md) for more
information on system time requirements.

## Weave Authentication

The Iota library connects your device with a particular Weave account. The user
must give their permission before your device can act on their behalf.

1.  You create a Google Cloud Platform project to represent your device.

Your Google Cloud Platform project acts as the entity requesting permission from
the user. It is also where you can track API usage, quota configuration, and
billing information related to your device. See the
[API_KEYS.md](/docs/API_KEYS.md) document for more information.

2.  The user authenticates with Google.

Our sample code assumes the user will run the `weave_client` command line script
to authenticate. In the real world, your mobile application should drive
authentication using one of these two libraries:

*   Android:
    [GoogleAuthUtil](https://developers.google.com/android/reference/com/google/android/gms/auth/GoogleAuthUtil).
    See also: [Authorizing with Google for REST
    APIs](https://developers.google.com/android/guides/http-auth).
*   iOS:
    [Google API Objective-C Client for REST](https://github.com/google/google-api-objectivec-client-for-rest)

These libraries will require an appropriate Android or iOS API Key. See the
[API_KEYS.md](/docs/API_KEYS.md) document for more information.

3.  The user requests a Registration Ticket from the Weave server.

Our sample code uses `weave_client` again for this step. In the real world, your
mobile application would call the
[`RegistrationTickets.insert`](https://developers.google.com/weave/v1/reference/cloud-api/registrationTickets/insert)
REST API to create a Registration Ticket.

4.  Securely pass the registration ticket to the device.

The Registration Ticket is a short-lived token. You have a few minutes at most
to give the ticket to the Iota library running on the device. The ticket should
be sent to the device over a secure channel. If it is intercepted in flight, the
eavesdropper could redeem the ticket and impersonate your device.

Our sample code accepts the registration ticket as a command line flag on Linux.
On the MW302 and QC4010, we add an `iota-register` command to the serial interface.

5.  Pass the Registration Ticket to Iota.

After you get the Registration Ticket onto the device you should pass it to the
Iota library using the host-specific registration function
(`host_iota_daemon_register`, or `mw_iota_daemon_register`, for example). This
will redeem the ticket for long lived OAuth2 credentials, and complete the
registration process.

In order for your device to redeem the registration ticket, it must have a
Server API Key and an OAuth client id and secret. See the
[API_KEYS.md](/docs/API_KEYS.md) document for more information.
