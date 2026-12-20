# Keep an SDK private

Only `src/libs/api/api.cpp` uses the SDK. It adds the SDK's private setting
to 41. The client should print `library=42 client=42`. Both the program
and the test fail to compile if they inherit the setting or include path.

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
