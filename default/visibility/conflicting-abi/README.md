# Two SDKs sharing one include directory

Both SDKs supply `-fshort-enums`. Check that Easypp selects `probesdk`
for `<probesdk/codec.h>` and `othersdk` for `<othersdk/other.h>`.
Both providers should appear in the explanation. The two sides should
report the same enum size.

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

The alternate `othersdk.pc` requests `-fno-short-enums`. Easypp should
identify both providers and their conflicting flags before compilation.

Run this from the example root. The change only affects a temporary copy.

```sh
demo=$(mktemp -d)
cp -R . "$demo/project"
cp -R broken/. "$demo/project/"
(cd "$demo/project" && easypp info)
```
