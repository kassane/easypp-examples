# A macro in the implementation

The implementation selects `<stddef.h>` through a macro and also includes
a private SDK. The standard header has no connection to the SDK. The
client checks that neither the SDK definition nor its include directory
escapes. Expect `library=42 client=42`.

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
