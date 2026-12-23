#include "thermostat/thermostat.hpp"

#include <grpcpp/grpcpp.h>

#include <iostream>

int main(int argc, char** argv)
{
    const std::string address = argc > 1 ? argv[1] : "127.0.0.1:50051";
    home::ThermostatService service;
    grpc::ServerBuilder builder;
    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);
    const auto server = builder.BuildAndStart();
    if (!server) {
        std::cerr << "cannot listen on " << address << '\n';
        return 1;
    }
    std::cout << "Listening on " << address << ". Press Ctrl+C to stop.\n" << std::flush;
    server->Wait();
}
