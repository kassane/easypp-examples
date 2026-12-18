# Windows zlib version with MXE

Use Linux with a trusted [MXE checkout](https://mxe.cc/) and the
prerequisites listed by MXE. Adjust the checkout path below.

```sh
export MXE_ROOT="$HOME/Projects/mxe"
easypp build --release --target x86_64-w64-mingw32.static
```

The target section of `easypp.conf` selects the MXE zlib recipe.
Easypp reuses the checkout's SDK across projects. A first build can
take a long time if MXE needs to compile MinGW. Add `--no-provision`
to require an existing installation.

Copy `build/x86_64-w64-mingw32.static/*/release/bin/version.exe` to
Windows or run it with Wine to print the linked zlib version.
