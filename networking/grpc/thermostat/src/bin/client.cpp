#include "thermostat/thermostat.hpp"

#include <grpcpp/grpcpp.h>

#include <charconv>
#include <chrono>
#include <iostream>
#include <string_view>

int main(int argc, char** argv)
{
    const std::string_view command = argc > 1 ? argv[1] : "";
    const bool set = command == "set" && argc == 4;
    if (!set && !(command == "get" && argc == 3)) {
        std::cerr << "usage: client set ROOM CELSIUS | client get ROOM\n";
        return 2;
    }

    const auto channel = grpc::CreateChannel("127.0.0.1:50051", grpc::InsecureChannelCredentials());
    const auto stub = home::Thermostat::NewStub(channel);
    grpc::ClientContext context;
    context.set_deadline(std::chrono::system_clock::now() + std::chrono::seconds(5));
    home::Setting setting;
    grpc::Status status;
    if (set) {
        const std::string_view text = argv[3];
        int celsius = 0;
        const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), celsius);
        if (error != std::errc() || end != text.data() + text.size()) {
            std::cerr << "not a whole number: " << text << '\n';
            return 2;
        }
        home::SetRequest request;
        request.set_room(argv[2]);
        request.set_celsius(celsius);
        status = stub->Set(&context, request, &setting);
    } else {
        home::GetRequest request;
        request.set_room(argv[2]);
        status = stub->Get(&context, request, &setting);
    }
    if (!status.ok()) {
        std::cerr << "error: " << status.error_message() << '\n';
        return 1;
    }
    std::cout << setting.room() << ": " << setting.celsius() << " C\n";
}
