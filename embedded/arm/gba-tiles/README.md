# Scrolling tiles on the Game Boy Advance

This example turns an 8×8 tile into a scrolling wave pattern. Clang builds
the ARM7TDMI firmware. [libgba](https://github.com/tarcisiofischer/libgba)
supplies the startup code, register definitions and cartridge linker script.

## Build and run

Use an LLVM installation with ARM support, LLD and llvm-objcopy. Install
libgba under `/usr`, or change the SDK paths in `src/firmware/gba/board.toml`
to match your installation. Install Python 3 and Pillow. Put libgba's
`tools` directory on `PATH` because its CMake install omits `img2bytes`.

```sh
export PATH="/path/to/libgba/tools:$PATH"
easypp build --board gba
easypp run --board gba
```

The build produces `build/firmware/gba/debug/firmware.gba`. The run command
opens the ROM in mGBA if its `mgba` executable is on `PATH`.

## Try a different tile

Edit `src/firmware/gba/wave.ppm`. Each group of three numbers is one RGB
pixel with channels from 0 to 15. Keep the image 8×8 with fewer than 16
distinct colors. The `@generate` rule in `easypp/generate.py` runs
`img2bytes` to produce `spritesheet_wave.inc` before compilation.
Rebuilding without changing the tile skips conversion.

The board uses `startup = "external"` because libgba defines `_start`.
Clang's `-fhosted` flag gives `main` the linkage that startup code expects.
This example needs no additional compiler runtime functions.
