# API Key and OAuth 2.0 Client ID Credentials

Your code needs a unique API key and OAuth2 token in order to make Weave API
requests to Google. These are security credentials that must be handled safely
on your device. If an attacker recovers them, they'll be able to make API
requests on your behalf, stealing your API quota and incurring costs for any
pay-to-call APIs enabled for the keys.

The following steps below walk you through the process of provisioning Server
API key and OAuth2 credentials for your device. You should also create an
Android API key and iOS API key for your mobile applications.

You can read more about API Keys in the following documents:

* [Setting up API keys](https://support.google.com/cloud/answer/6158862)
* [Best practices for securely using API keys](https://support.google.com/cloud/answer/6310037)
* [Authorizing with Google for REST APIs](https://developers.google.com/android/guides/http-auth) (Android-specific)

## Create Weave API credentials using the IoT Developers Console

Use the IoT Developer Console to generate the required [API key and OAuth 2.0
client ID credentials](https://developers.google.com/weave/guides/apps-tools/developers-console).

The OAuth 2.0 client ID, OAuth 2.0 client secret, and API key appear in the
console after you generate them. If the credentials were generated properly,
then you can continue by writing a header to contain the credentials.

# Write a header to contain the credentials

For `libiota` to get the credentials without tracking them, the credentials
should be placed in a header file, and the location of the header file should be
specified in a global environment variable.

Follow these steps:

1.  Write the header file.

```c
#define IOTA_OAUTH2_API_KEY "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
#define IOTA_OAUTH2_CLIENT_ID "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
#define IOTA_OAUTH2_CLIENT_SECRET "xxxxxxxxxxxxxxxxxxxxxxxx"
```

2.  Set the IOTA_OAUTH2_KEYS_HEADER environment variable.

```
export IOTA_OAUTH2_KEYS_HEADER=~/path/to/iota_keys_header_file.h
```
