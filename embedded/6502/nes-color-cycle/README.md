# Color cycle on the NES

This example cycles the NES background palette color while waiting for
vertical blank. It is a port of the `color-cycle` example from the
[llvm-mos-sdk](https://github.com/llvm-mos/llvm-mos-sdk), built with
[easypp](https://github.com/tcanabrava/easypp) instead of CMake.

## Build and run

Use the LLVM-MOS clang toolchain and put its `bin` directory on `PATH`.
The board uses `toolchain = "clang"` with triple `mos-nes-nrom`, so easypp
invokes plain `clang --target=mos-nes-nrom` and the driver loads
`mos-nes-nrom.cfg` for include paths, linker search paths and the
linker script.

```sh
export PATH="/path/to/llvm-mos-sdk/bin:$PATH"
easypp build --board nes
easypp run --board nes
```

The build produces `build/firmware/nes/debug/firmware.elf`, which is an
iNES ROM image rather than a traditional ELF. The run command opens it in
[Mesen](https://github.com/nesdev-org/MesenCE) if its `Mesen` executable is on `PATH`.

## Why ldflags are needed

easypp links firmware with `-nostdlib`, which drops the default libraries
the mos clang driver would add. The board restores them with
`ldflags = ["-l:crt0.o", "-lcrt", "-lc"]`. The colon form matters:
nes-nrom ships a bare `crt0.o` object instead of a `libcrt0.a` archive,
and that object carries the NES reset vector plus the
`__rom_poke_table_size` symbol the linker script requires.

The startup directory holds a copy of nes-nrom's `link.ld`. Its
`INCLUDE` directives resolve against the `-L` paths from
`mos-nes-nrom.cfg`, so the copy stays small and portable.
