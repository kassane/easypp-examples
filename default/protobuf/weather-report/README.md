# Weather report with Protocol Buffers

This example defines a weather report in two `.proto` files, encodes it, and
compares its size with the same report in JSON.

Install `protoc`, the Protocol Buffers C++ development package and a C++
compiler, then run these commands from this directory.

```sh
easypp run
easypp test
```

| File | What it shows |
| --- | --- |
| [report.proto](src/libs/forecast/proto/weather/report.proto) | Messages, a repeated field and an import |
| [units.proto](src/libs/forecast/proto/weather/units.proto) | The imported enum and message |
| [forecast.hpp](src/libs/forecast/forecast.hpp) | A library that exposes the generated types |
| [forecast_test.cpp](src/tests/forecast_test.cpp) | A round trip, and rejecting truncated input |

`forecast.hpp` includes `<weather/report.pb.h>`. Easypp finds the matching
schema in the library's `proto` folder, runs `protoc` for it and its import,
and links the runtime. There is no build file to write. Edit either schema
and run `easypp build --explain` to see what is generated again.
