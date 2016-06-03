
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

# Create a Google Cloud Platform project

The Google Cloud Platform project will contain the list of APIs that your device
is allowed to invoke and the credentials associated with it.

1. Log into the [API console](https://cloud.google.com/console/project).
2. Click *Create Project*.
3. Give the project a name, for example, "Acme Smart Light Project".

At this point you should wait for the project dashboard to appear.  It can take
a while.  You should see a progress indicator in the top-right header, around
the notifications bell icon.

If you reload the page before the dashboard appears you'll need to select your
project from the list of projects and then click on the "Google Cloud
Platform" text in the top-left of the header to return to the dashboard.

# Create an OAuth Client ID

The OAuth Client ID is used to associate a device with a user.  This is the
credential that grants your device permission to act on behalf of the user.
Follow these steps to create one:

4. Click the "Use Google APIs" card.
5. Click "Credentials" in the left-side "API Manager" menu.

First, configure the OAuth Consent Screen.  This screen will be displayed by
your Android or iOS application when a user sets up your device.

6. Click the "OAuth consent screen" tab.
7. Enter the name of your product in the "Product name shown to users", for
   example, "Acme Smart Light".
8. Enter any of the optional information.
9. Save the changes.

Next up, you'll need to create the OAuth Client ID.  From the "Credentials" tab
of the "Credentials" menu:

10. Click the "Create Credentials" dropdown and select "OAuth Client ID".
11. From the radio options, select "Other".
12. Name the credentials.  This name is only visible in your client dashboard,
    and helps you distinguish between various credentials you may have
    provisioned.  A reasonable name might be, "Acme Smart Light OAuth
    Credentials".

At this point you will be presented with a Client ID and Client Secret.  These
should be placed in the `oauth2_client_id` and `oauth2_client_secret` fields of
the `IotaOauth2Keys` struct passed to the platform specific daemon_create
function (for example, `host_daemon_create` or `mw_daemon_create`).  These
keys should be stored securely on your device, in a manner that allows them
to be updated in the field should be become compromised.

Now create a Server API Key.

13. Click "Credentials" in the left-side "API Manager" menu.
14. Click the "Create Credentials" dropdown and select "API Key".
15. Click the "Server Key" button.
16. Enter a name for the key.
17. Click "Create".

You'll be presented with an API Key, which should be placed in the
`oauth2_api_key` of the `IotaOauth2Keys` struct as mentioned in step 12.

Finally, you need to enable the "Weave API" for this project.

18. Click "Overview" in the left-side "API Manager" menu.
19. Search for "Weave API".
20. Click on "Weave API".
21. Select "Enable".
