#pragma once

#include <weather/report.pb.h>

#include <optional>
#include <string>
#include <string_view>

namespace forecast {

weather::Report sample();

// The warmest day, or nullptr for an empty report.
const weather::Day* warmest(const weather::Report& report);

std::string encode(const weather::Report& report);

// Returns no report if the bytes are damaged or truncated.
std::optional<weather::Report> decode(std::string_view bytes);

std::string to_json(const weather::Report& report);

} // namespace forecast
