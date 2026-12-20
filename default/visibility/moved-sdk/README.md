# Relocate a private link dependency

Only `api.cpp` calls the codec. The public header exposes `answer()`.
The client should print `library=42 client=42` with either linkage.
Start with both libraries in one project. Then try the relocation below.

## Try it

Use Linux, Clang with libstdc++ and Easypp with visibility inference.

```sh
easypp info --explain
easypp run
easypp test
easypp run --release --linkage shared
```

## Move the SDK

The following experiment uses pkgconf 3.0.11 as pkg-config. Run it in a
shell from the example root. It builds the codec separately in a temporary
directory, installs the static API, and moves the SDK before linking a
fresh client. Only the pkg-config search path changes after the move.

```sh
work=$(mktemp -d)
mkdir -p "$work/codec/src/libs" "$work/demo/src/libs"
cp -R src/libs/probesdk "$work/codec/src/libs/"
cp -R src/libs/api "$work/demo/src/libs/"
cp -R src/bin "$work/demo/src/"
(cd "$work/codec" && easypp install --release --linkage static --prefix "$work/sdk")
(cd "$work/demo" && PKG_CONFIG_PATH="$work/sdk/lib/pkgconfig" easypp install --release --linkage static --prefix "$work/prefix")
mv "$work/sdk" "$work/relocated"
export PKG_CONFIG_PATH="$work/prefix/lib/pkgconfig:$work/relocated/lib/pkgconfig"
clang++ src/bin/client.cpp $(pkg-config --cflags --libs api) -o "$work/client"
"$work/client"
```

The static package uses `Requires.internal` to find the moved SDK.
Older pkg-config implementations may rely on the original search path.
