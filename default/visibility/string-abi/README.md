# Return a string across a library boundary

The private SDK selects the old libstdc++ string ABI through
`-D_GLIBCXX_USE_CXX11_ABI=0`. The public function returns a
`std::string`, so both sides need that setting for the symbol to link.
The program should print `ready`.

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
