# Easypp example catalog

Projects are organized as `type/library/project`. Use `easypp --search`
to list them, then choose one by its path:

```sh
easypp --new desktop/qt/qt-tasks
cd qt-tasks
easypp build
```

`easypp --new` creates `default/cli/hello`. Each example’s README records
its toolchain and library requirements.

For cross-compilation, try the [Cortex-M ticker](embedded/arm/firmware-ticker)
with GCC, [GBA tiles](embedded/arm/gba-tiles) with Clang and generated
assets, or [ARM64 Linux](systems/qemu/qemu-cpp) with GCC or Zig.
[Kernel dice](systems/linux/kernel-dice) combines a kernel module and a
user-space client.

The LLVM-MOS SDK examples use driver-managed linking. Try the
[NES color cycle](embedded/6502/nes-color-cycle),
[Commodore 64 raster bar](embedded/6502/c64-raster),
[Atari 8-bit joystick trail](embedded/6502/atari-trail), or
[Commander X16 string art](embedded/6502/cx16-strings).

Easypp copies ordinary files as they are. A file ending in `.tera` is a
UTF-8 Tera template. Easypp renders it and removes the suffix. Templates
can use `project_name`, `clang_format`, and `clang_tidy`.

Original examples are MIT licensed. Imported examples retain their
upstream licenses, including the notices in
[KMines](desktop/kf6/kmines/LICENSES) and [VTE](desktop/gtk/vte/COPYING.README).
