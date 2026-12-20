# Agree on enum size

The SDK supplies `-fshort-enums` to the implementation. Clients also
need this setting because the public API exposes `Status`. The two sides
compare sizes using an integer, so a mismatch is safe to observe.
Expect `library=1 client=1` on x86-64 Linux.

## Try it

Use Linux, Clang with libstdc++ and Easypp with visibility inference.
Install pkg-config. The project’s `.env` points it at the small SDK in
`sdk/pc`. No system SDK installation is needed.

```sh
easypp info --explain
easypp run
easypp test
easypp run --release --linkage shared
```
