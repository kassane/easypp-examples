# Kernel dice roller

An example of one project with a Linux kernel module, a C++ library, and a
command-line client. The module registers a read-only character device,
`/dev/easypp-d20`. Every nonempty read returns one byte containing a fresh
roll from 1 to 20. The C++ library talks to the device and validates the
response. The client asks for three rolls and prints them.

```text
src/kernel-module/easypp_d20.c   kernel module and character device
src/libs/dice/                  C++ device interface
src/bin/roll.cpp                command-line client
src/tests/dice_test.cpp         protocol tests with an in-memory stream
```

## Build on the host

```sh
easypp build --binaries
easypp test
```

These commands build the user-space client and test the protocol without
loading the module. With matching kernel headers installed, `easypp build`
also builds `build/kernel-module/<kernel-release>/easypp_d20.ko`.
Running the client requires the device. Use QEMU to try it without
loading a module on your host.

## Try it in QEMU

From this directory, point easypp to a
[configured ARM64 kernel build](https://github.com/tcanabrava/easypp/blob/main/docs/platforms.md#linux-kernel-modules) with
an `arch/arm64/boot/Image` and `CONFIG_DEVTMPFS=y`. The guest uses devtmpfs
to expose the device after the module registers it.

```sh
easypp kernel-test --target aarch64-linux-gnu --kernel-build /path/to/kernel-build --program roll
```

easypp builds the module and client, loads the module inside the guest,
runs the client, and unloads the module. The console shows three d20 rolls.
The same invocation checks that the rolls are in range by requiring the client
to exit successfully.
