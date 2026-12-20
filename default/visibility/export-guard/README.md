# A producer-only include

When compiling the shared library, Easypp defines `api_EXPORTS` for
`api.cpp`. The public header uses this guard to include a private file
only for the producer. The client checks that it never gets the export
definition. Both linkages should print two values of 42.

## Try it

Use Linux, Clang with libstdc++ and Easypp with visibility inference.

```sh
easypp info --explain
easypp run
easypp test
easypp run --release --linkage shared
```
