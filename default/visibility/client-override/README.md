# A per-file ABI override

The library's SDK requires short enums. Even though the client never
includes the SDK, it must agree on the size of the public `Status` enum.
The program prints the size measured on each side.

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

## Reproduce the error

The alternate `easypp.conf` requests `-fno-short-enums` for the
client. Easypp should report the source file and both enum flags.

Run this from the example root. The change only affects a temporary copy.

```sh
demo=$(mktemp -d)
cp -R . "$demo/project"
cp -R broken/. "$demo/project/"
(cd "$demo/project" && easypp info)
```
