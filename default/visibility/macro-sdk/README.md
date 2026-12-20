# A macro selects a public SDK

The only reference to the SDK is a macro-expanded include in `api.h`.
The SDK defines `PUBLIC_SETTING` as 42. Both clients use the definition
without naming the package. Expect `library=42 client=42`.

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
