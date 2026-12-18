# Formatted table with vcpkg

Put the bootstrapped vcpkg executable on PATH or set `VCPKG_ROOT` to
the vcpkg checkout. Run `easypp run --release`. Easypp generates a
manifest for the `fmt` port under `build/deps/` and links the library.
The program prints the squares of the numbers 1 through 5.

Use `easypp run --release --no-provision` to check reuse.
