# An SDK setting selects a private header

An include macro selects the SDK. Its `PUBLIC_SETTING` then enables a
second macro in `api.cpp`. That second include must stay in the
implementation because it needs a private file. Expect two values of 42.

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

The alternate public header expands the private include after the SDK
sets `PUBLIC_SETTING`. Easypp should name `api.h` and `private/detail.h`.

Run this from the example root. The change only affects a temporary copy.

```sh
demo=$(mktemp -d)
cp -R . "$demo/project"
cp -R broken/. "$demo/project/"
(cd "$demo/project" && easypp info)
```
