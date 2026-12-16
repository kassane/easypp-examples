# Color cycle on the NES

This example cycles the NES background palette color while waiting for
vertical blank. It is a port of the `color-cycle` example from the
[llvm-mos-sdk](https://github.com/llvm-mos/llvm-mos-sdk), built with
[easypp](https://github.com/tcanabrava/easypp) instead of CMake.

## Build and run

Install the full [LLVM-MOS SDK](https://github.com/llvm-mos/llvm-mos-sdk/releases)
and put its `bin` directory first on `PATH`. Install Mesen for the run command.

```sh
export PATH="/path/to/llvm-mos/bin:$PATH"
easypp build --board nes
easypp run --board nes
```

With `startup = "driver"`, the SDK selects the NROM linker script,
startup objects and runtime libraries. The linker produces an iNES image
and easypp copies it to `build/firmware/nes/debug/firmware.nes`.
