# Thermostat service with gRPC

A server keeps a target temperature for each room, and a client changes it
over gRPC. Both come from one [schema](src/libs/thermostat/thermostat.proto).

Install `protoc`, `grpc_cpp_plugin`, the Protocol Buffers and gRPC C++
development packages and a C++ compiler. Start the server from this directory.

```sh
easypp run server
```

Then use the client in another terminal.

```sh
easypp run client -- set kitchen 21
easypp run client -- get kitchen
```

[thermostat.hpp](src/libs/thermostat/thermostat.hpp) includes
`<thermostat.grpc.pb.h>`. That ending tells easypp to generate the service
classes as well as the messages, and to link gRPC.

`easypp test` starts a server on a free port and calls it through the
generated client. The [test](src/tests/thermostat_test.cpp) also covers an
unknown room and a rejected temperature.

The server accepts unencrypted connections from this computer only. Use gRPC's
TLS credentials before accepting connections from other computers.
