# Sensor log with Protocol Buffers in C

This example encodes sensor readings with [protobuf-c](https://github.com/protobuf-c/protobuf-c)
and adds them up after decoding.

Install `protoc`, `protoc-gen-c`, the `libprotobuf-c` development package and
a C compiler, then run these commands from this directory.

```sh
easypp run
easypp test
```

[sensor.c](src/libs/sensor/sensor.c) includes `reading.pb-c.h`. That ending
tells easypp to generate C code from
[reading.proto](src/libs/sensor/reading.proto). The library keeps the
generated types out of [sensor.h](src/libs/sensor/sensor.h), so its users do
not need to know about Protocol Buffers. The [test](src/tests/sensor_test.c)
also checks that truncated input is rejected.
