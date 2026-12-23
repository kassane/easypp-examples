#include "forecast/forecast.hpp"

#include <iostream>

namespace {

bool check(bool passed, const char* what)
{
    if (!passed) {
        std::cerr << "failed: " << what << '\n';
    }
    return passed;
}

} // namespace

int main()
{
    const std::string bytes = forecast::encode(forecast::sample());
    const auto copy = forecast::decode(bytes);

    bool passed = check(copy.has_value(), "decode an encoded report");
    if (copy) {
        passed &= check(copy->days_size() == 3, "keep every day");
        passed &= check(copy->days(1).condition() == weather::CONDITION_RAINY, "keep the imported enum");
        passed &= check(forecast::warmest(*copy)->name() == "Wednesday", "find the warmest day");
    }
    passed &= check(!forecast::decode(std::string_view(bytes).substr(0, bytes.size() - 1)), "reject truncated bytes");
    passed &= check(forecast::warmest({}) == nullptr, "accept an empty report");
    return passed ? 0 : 1;
}
