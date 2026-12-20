# Which dependencies reach the client?

Each directory is a complete Easypp project. A small library in
`src/libs/api` exports a header. A program in `src/bin` and a test in
`src/tests` use the library. Follow the include from the program to
`api.h`, then compare it with the includes in `api.cpp`.

Use Linux, Clang with libstdc++, pkg-config and a version of Easypp that
supports dependency visibility. When a project needs an external package,
its `.env` selects a small local SDK. You can try the projects offline.

From this directory, start with the private SDK example.

```sh
cd private-control
easypp info --explain
easypp run
easypp test
easypp run --release --linkage shared
```

The explanation should mark `probesdk` private. The program and test both
check whether they can see the SDK's definition or include directory.
Compare this with `short-enum`, where the SDK changes the size of an enum
exposed in the public header.

| Project | What to look for |
| --- | --- |
| [Private control](private-control) | Only the implementation needs the SDK definition. |
| [Unrelated macro](unrelated-macro) | Selecting a standard header through a macro keeps the SDK private. |
| [Short enum](short-enum) | Both sides agree on the size of a public enum. |
| [String ABI](string-abi) | A function returning a string links with the selected libstdc++ ABI. |
| [Conflicting ABI](conflicting-abi) | Two packages share a directory. Try making their enum flags disagree. |
| [Client override](client-override) | Try overriding an SDK requirement for just one client source. |
| [Macro header](macro-header) | Try moving a macro-expanded private include into a public header. |
| [Macro SDK](macro-sdk) | A macro selects a public SDK and clients inherit its definition. |
| [Macro SDK private](macro-sdk-private) | Try exposing a private include activated by the SDK definition. |
| [Export guard](export-guard) | Only the shared library producer sees the export definition. |
| [Markdown example](readme) | A code sample next to the library has no effect on discovery. |
| [Moved SDK](moved-sdk) | Install the codec separately and move it before linking a fresh client. |

## Check installed packages

The optional checker needs Python 3.9 or newer, CMake 3.25 or newer, Ninja
and `easypp` on PATH. The relocation exercise was tested with pkgconf 3.0.11
as pkg-config and relies on its support for `Requires.internal`.

```sh
python3 check.py --case short-enum
python3 check.py
python3 check.py --backend cmake
```

Each command checks static and shared builds in temporary directories.
The default uses `easypp install`. The CMake option builds and installs
the result of `easypp export-cmake`. Both run the installed program and
build independent clients with pkg-config and CMake.

For projects with a `broken/` directory, the checker also applies those
files to a fresh copy. It checks the diagnostic and verifies that Easypp
stops before installation. Each project README includes the manual steps.
