Dependencies:

```
sudo apt-get install libcurl4-openssl-dev
```
Test Dependencies:

```
sudo apt-get install libgoogle-perftools-dev
```

Code Generation Dependencies:

```
sudo apt-get install python-jinja2
```
-   weave-schema repository from https://weave.googlesource.com/weave/schema

Build the core library:

```
make
```

## Testing an Example

### Build

Build an example:

```
make -C examples/host/light
```

### Register a Device

Test an example:

Get the [weave_client]
(https://developers.google.com/weave/v1/dev-guides/devtools/).

Dependencies:

-   python-googleapi

[Add an account]
(https://developers.google.com/weave/v1/dev-guides/devtools/weave_client#adding_a_new_account),
then:

Then get a registration ticket:

```
./weave_client.sh device -n
```

Which results in:

```
Ticket ID: xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
User email: youraccount@gmail.com
Created on: 2016-04-25 07:52:55
Expires on: 2016-04-25 07:56:55
```

Then run:

```
./out/host/examples/light/light -r xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
```
