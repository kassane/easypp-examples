#include <iostream>
#include <nlohmann/json.hpp>

int main()
{
    const nlohmann::json message = { { "language", "C++" }, { "standard", 23 } };
    std::cout << message.dump(2) << '\n';
}
