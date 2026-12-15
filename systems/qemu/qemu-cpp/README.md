# C++ on ARM64 Linux with QEMU

This example builds a byte checksum library, a console program, and a test
using the C++ standard library. The checksum is the sum of the bytes modulo 256.

From this directory, build and run on your host:

```sh
easypp run
easypp test
```

With the [ARM64 toolchain and QEMU user-mode tools](https://github.com/tcanabrava/easypp/blob/main/docs/platforms.md#cross-compiling-for-linux-in-qemu),
cross-build and run the same program and test:

```sh
easypp run --target aarch64-linux-gnu
easypp test --target aarch64-linux-gnu
```

The ARM64 executable prints `ARM64 checksum: 42`. The test covers an empty
input, byte addition, and wraparound.

## Cross-compile with Zig and musl

With Zig and `qemu-aarch64` on your path, try a musl target in a subshell
so the compiler settings apply only to this build.

```sh
(
    export CC="zig cc" CXX="zig c++"
    easypp run --release --target aarch64-linux-musl
    easypp test --release --target aarch64-linux-musl
)
```

Zig supplies musl. If easypp warns that it found no external sysroot,
the compiler can still use its built-in defaults.
