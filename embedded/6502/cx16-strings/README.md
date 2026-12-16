# Commander X16 string art

This C++ example draws four curves from straight lines on a 320×240
display. It moves the endpoints along adjacent sides of a square and
waits for vertical sync between steps. Change the step size in `main.cpp`
to adjust the spacing.

## Build and run

Install the full [LLVM-MOS SDK](https://github.com/llvm-mos/llvm-mos-sdk/releases)
and put its `bin` directory first on `PATH`. The run command uses
the Commander X16 emulator (`x16emu`).

```sh
export PATH="/path/to/llvm-mos/bin:$PATH"
easypp build --board cx16
easypp run --board cx16
```

The `mos-cx16` driver supplies the startup code, runtime libraries and
linker script. The executable is `build/firmware/cx16/debug/firmware.prg`.
