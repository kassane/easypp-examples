#include "forecast.hpp"

#include <google/protobuf/util/json_util.h>

#include <algorithm>
#include <stdexcept>

namespace {

void add_day(weather::Report& report, const char* name, weather::Condition condition, double celsius)
{
    weather::Day* day = report.add_days();
    day->set_name(name);
    day->set_condition(condition);
    day->mutable_high()->set_celsius(celsius);
}

} // namespace

namespace forecast {

weather::Report sample()
{
    weather::Report report;
    report.set_city("Lisbon");
    add_day(report, "Monday", weather::CONDITION_SUNNY, 24.5);
    add_day(report, "Tuesday", weather::CONDITION_RAINY, 19.0);
    add_day(report, "Wednesday", weather::CONDITION_SUNNY, 27.0);
    return report;
}

const weather::Day* warmest(const weather::Report& report)
{
    const auto& days = report.days();
    const auto day = std::max_element(days.begin(), days.end(),
        [](const weather::Day& a, const weather::Day& b) { return a.high().celsius() < b.high().celsius(); });
    return day == days.end() ? nullptr : &*day;
}

std::string encode(const weather::Report& report)
{
    std::string bytes;
    if (!report.SerializeToString(&bytes)) {
        throw std::runtime_error("cannot encode the report");
    }
    return bytes;
}

std::optional<weather::Report> decode(std::string_view bytes)
{
    weather::Report report;
    if (!report.ParseFromArray(bytes.data(), static_cast<int>(bytes.size()))) {
        return std::nullopt;
    }
    return report;
}

std::string to_json(const weather::Report& report)
{
    std::string json;
    const auto status = google::protobuf::util::MessageToJsonString(report, &json);
    if (!status.ok()) {
        throw std::runtime_error("cannot write the report as JSON");
    }
    return json;
}

} // namespace forecast
