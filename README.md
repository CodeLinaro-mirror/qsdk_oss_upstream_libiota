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

### Cross-compiling

#### libiota users

In order to cross-compile, all you need to configure is `CROSS_COMPILE`.
So if you have a toolchain in a path like `/opt/vendor/bin/arm-linux-gcc`, do:

```
make CROSS_COMPILE=/opt/vendor/bin/arm-linux-
```

All the individual programs are available under the standard names like `CC`
and `CXX` too for more unusual setups.

#### libiota developers

*** note
**Note:** This is only for developers who are hacking on libiota itself.
***

The build supports transparently downloading & using a few cross-compilers.
Just add `cross-<arch>` to the command line in addition to the target you
want to actually build.

This will cross-compile for an armv7 (hard float) target:

```
make cross-arm all
```

These are all the targets currently available:

| Target | Description |
|--------|-------------|
| `cross-clang`           | Build using `clang` for the native system |
| `cross-clang-asan`      | Same as above, but also enable Address Sanitizer |
| `cross-clang-3.6`       | Build using `clang-3.6` for the native system |
| `cross-clang-3.6-asan`  | Same as above, but also enable Address Sanitizer |
| `cross-arm`             | Build for armv7a/little-endian/32-bit using gcc |
| `cross-mipsel`          | Build for mips/little-endian/32-bit using gcc |
| `cross-x86`             | Build for x86/32-bit using gcc |
| `cross-x86_64`          | Build for x86_64/64-bit using gcc |

# Testing

### Run tests

```
make test
```

### Cross-testing

The build supports using qemu to run non-native tests.

This will run armv7 tests through qemu:

```
make cross-arm test
```
