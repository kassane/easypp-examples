#pragma once

#include <thermostat.grpc.pb.h>

#include <map>
#include <mutex>
#include <string>

namespace home {

// Keeps the target temperature of each room in memory.
class ThermostatService final : public Thermostat::Service {
public:
    grpc::Status Set(grpc::ServerContext* context, const SetRequest* request, Setting* response) override;
    grpc::Status Get(grpc::ServerContext* context, const GetRequest* request, Setting* response) override;

private:
    std::mutex mutex_;
    std::map<std::string, int> rooms_;
};

} // namespace home
