# A code sample beside a library

Open `src/libs/api/README.md`. It shows how the implementation uses
a private header. The example in the Markdown file should have no effect
on the public API. The client should get 42.

## Try it

Use Linux, Clang with libstdc++ and Easypp with visibility inference.

```sh
easypp info --explain
easypp run
easypp test
easypp run --release --linkage shared
```
