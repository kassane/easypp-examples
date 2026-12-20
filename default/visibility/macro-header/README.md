# Keep a macro-expanded include private

The implementation selects `private/detail.h` with an include macro.
The installed header declares only `answer()`. The program should
print two values of 42.

## Try it

Use Linux, Clang with libstdc++ and Easypp with visibility inference.

```sh
easypp info --explain
easypp run
easypp test
easypp run --release --linkage shared
```

## Reproduce the error

The alternate `api.h` asks clients to include a file that will be
omitted at installation. Easypp should report both header paths.

Run this from the example root. The change only affects a temporary copy.

```sh
demo=$(mktemp -d)
cp -R . "$demo/project"
cp -R broken/. "$demo/project/"
(cd "$demo/project" && easypp info)
```
