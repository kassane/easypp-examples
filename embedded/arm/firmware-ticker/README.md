# Cortex-M3 firmware ticker

This freestanding C++ example runs on QEMU's MPS2 AN385. It writes to UART
through memory-mapped registers and uses the Cortex-M SysTick interrupt to
print a recurring `tick`. A global C++ constructor calls the shared ticker
library before `main()`. The firmware checks the constructor result,
initialized data, and zero-initialized data before enabling interrupts.

With the Arm bare-metal GCC C/C++ toolchain and QEMU installed, run:

```sh
easypp build
easypp test
easypp run --board mps2-an385
```

The console starts with `startup checks passed`, then prints `tick` until you
stop QEMU with Ctrl+C.

`easypp build` discovers the board under `src/firmware/` and compiles the
shared ticker library for both the board and the host. Use
`easypp build --board mps2-an385` for the firmware alone. The firmware
output is `build/firmware/mps2-an385/debug/firmware.elf`. The host tests
exercise the same library without starting QEMU.

The built-in board supplies startup code and the linker script. See
[GBA tiles](../gba-tiles) for a board that gets both from an external SDK.
