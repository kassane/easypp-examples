#include "thermostat.hpp"

namespace home {

grpc::Status ThermostatService::Set(grpc::ServerContext*, const SetRequest* request, Setting* response)
{
    if (request->celsius() < 5 || request->celsius() > 30) {
        return {grpc::StatusCode::INVALID_ARGUMENT, "choose a temperature from 5 to 30"};
    }
    const std::lock_guard lock(mutex_);
    rooms_[request->room()] = request->celsius();
    response->set_room(request->room());
    response->set_celsius(request->celsius());
    return grpc::Status::OK;
}

grpc::Status ThermostatService::Get(grpc::ServerContext*, const GetRequest* request, Setting* response)
{
    const std::lock_guard lock(mutex_);
    const auto room = rooms_.find(request->room());
    if (room == rooms_.end()) {
        return {grpc::StatusCode::NOT_FOUND, "no setting for " + request->room()};
    }
    response->set_room(room->first);
    response->set_celsius(room->second);
    return grpc::Status::OK;
}

} // namespace home
