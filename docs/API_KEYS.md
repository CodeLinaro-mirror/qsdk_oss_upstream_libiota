
# API Keys

Your code needs a unique API Key and OAuth2 token in order to make API
requests to Google.  These are security credentials that must be handled
safely on your device.  If an attacker recovers them they will be able to
make API requests on your behalf, stealing your API quota and incurring costs
for any pay-to-call APIs enabled for the keys.

The steps below walk through the process of setting up a Google Cloud
Platform project and provisioning OAuth2 and a Server API Key for your
device.  You should also create an Android API Key and iOS API Key for your
mobile applications.

You can read more about API Keys in the following documents:
* [Setting up API Keys](https://support.google.com/cloud/answer/6158862)
* [Best practices for securely using API keys](https://support.google.com/cloud/answer/6310037)
* [Authorizing with Google for REST APIs](https://developers.google.com/android/guides/http-auth) (Android specific)

# Create API Keys Using the Weave Developers Console

The Google Weave Developers Console can generate the required API keys if given
the project and a name.

1. Log into the [Developers Console](https://weave.google.com/console).
2. Select *Your products* from the sidebar.
3. Click the *+* button to create a new product.
4. Enter a project and product name and click *Create*.
5. Select an operating system and click *Save Changes*.
6. Select the *Weave Configuration* Tab and click *Enable Weave API With These
   Credentials*.

The client ID, client secret, and API key should be created and listed on the
configuration tab. If the keys were generated properly, then you can continue by
writing a header to contain the keys.

# Write a Header to Contain the Keys

In order for Libiota to get the keys without tracking them, the keys should be
placed in a header file, and the location of the header file should be specified
in a global environment variable.

1. Write the header file.

```c
#define IOTA_OAUTH2_API_KEY "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
#define IOTA_OAUTH2_CLIENT_ID "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
#define IOTA_OAUTH2_CLIENT_SECRET "xxxxxxxxxxxxxxxxxxxxxxxx"
```

2. Set the IOTA_OAUTH2_KEYS_HEADER environment variable.

```
export IOTA_OAUTH2_KEYS_HEADER=~/path/to/iota_keys_header_file.h
```

