#include "thermostat/thermostat.hpp"

#include <grpcpp/grpcpp.h>

#include <chrono>
#include <iostream>
#include <string>

namespace {

bool check(bool passed, const char* what)
{
    if (!passed) {
        std::cerr << "failed: " << what << '\n';
    }
    return passed;
}

void limit(grpc::ClientContext& context)
{
    context.set_deadline(std::chrono::system_clock::now() + std::chrono::seconds(20));
}

} // namespace

int main()
{
    // Port 0 lets the system pick a free port, so tests can run side by side.
    int port = 0;
    home::ThermostatService service;
    grpc::ServerBuilder builder;
    builder.AddListeningPort("127.0.0.1:0", grpc::InsecureServerCredentials(), &port);
    builder.RegisterService(&service);
    const auto server = builder.BuildAndStart();
    if (!server) {
        std::cerr << "cannot start the server\n";
        return 1;
    }
    const auto stub = home::Thermostat::NewStub(
        grpc::CreateChannel("127.0.0.1:" + std::to_string(port), grpc::InsecureChannelCredentials()));

    const auto set = [&](const char* room, int celsius) {
        grpc::ClientContext context;
        limit(context);
        home::SetRequest request;
        request.set_room(room);
        request.set_celsius(celsius);
        home::Setting setting;
        return stub->Set(&context, request, &setting);
    };
    const auto get = [&](const char* room, home::Setting& setting) {
        grpc::ClientContext context;
        limit(context);
        home::GetRequest request;
        request.set_room(room);
        return stub->Get(&context, request, &setting);
    };

    home::Setting setting;
    bool passed = check(set("kitchen", 21).ok(), "set a room");
    passed &= check(get("kitchen", setting).ok() && setting.celsius() == 21, "read the room back");
    passed &= check(get("attic", setting).error_code() == grpc::StatusCode::NOT_FOUND, "report an unknown room");
    passed &= check(set("kitchen", 80).error_code() == grpc::StatusCode::INVALID_ARGUMENT, "reject a dangerous value");
    server->Shutdown();
    return passed ? 0 : 1;
}
