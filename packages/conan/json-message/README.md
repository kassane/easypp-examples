# JSON message with Conan

Run `easypp run --release` with Conan 2 available. Easypp installs
`nlohmann_json/3.12.0` from the package list in `easypp.conf` and uses
the resulting headers to serialize a C++ object. The message should
contain `"language": "C++"` and `"standard": 23`.

Run `easypp run --release --no-provision` to reuse the installation.
For a project with a hand-written Conan manifest, see
[conan-json](../../../default/conan/conan-json).
