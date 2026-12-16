# Commodore 64 raster bar

A blue and cyan bar sweeps vertically across the border and background.
The program waits for the VIC-II raster counter to reach each stripe,
then writes the next pair of colors. Try changing the palette in `main.c`.

## Build and run

Install the full [LLVM-MOS SDK](https://github.com/llvm-mos/llvm-mos-sdk/releases)
and put its `bin` directory first on `PATH`. The run command uses
VICE (`x64sc`).

```sh
export PATH="/path/to/llvm-mos/bin:$PATH"
easypp build --board c64
easypp run --board c64
```

The `mos-c64` driver supplies the startup code, runtime libraries and
linker script. The executable is `build/firmware/c64/debug/firmware.prg`.
