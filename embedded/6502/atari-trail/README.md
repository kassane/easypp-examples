# Atari 8-bit joystick trail

A trail moves across the text screen, wrapping at the edges. Steer with
the first joystick. Hold the trigger to erase as you move. The program
uses the Atari OS clock for timing and reads the joystick shadow registers.

## Build and run

Install the full [LLVM-MOS SDK](https://github.com/llvm-mos/llvm-mos-sdk/releases)
and put its `bin` directory first on `PATH`. The run command uses
Atari800 (`atari800`).

```sh
export PATH="/path/to/llvm-mos/bin:$PATH"
easypp build --board atari8
easypp run --board atari8
```

The `mos-atari8-dos` driver supplies the startup code, runtime libraries and
linker script. The executable is `build/firmware/atari8/debug/firmware.xex`.
