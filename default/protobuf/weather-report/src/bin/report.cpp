#include "forecast/forecast.hpp"

#include <iostream>

int main()
{
    const weather::Report report = forecast::sample();
    const std::string bytes = forecast::encode(report);
    const std::string json = forecast::to_json(report);

    std::cout << json << '\n';
    std::cout << "Protocol Buffers: " << bytes.size() << " bytes, JSON: " << json.size() << " bytes\n";
    if (const weather::Day* day = forecast::warmest(report)) {
        std::cout << "Warmest day in " << report.city() << ": " << day->name() << '\n';
    }
}
