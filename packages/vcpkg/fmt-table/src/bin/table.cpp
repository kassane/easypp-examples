#include <fmt/format.h>

int main()
{
    for (int n = 1; n <= 5; ++n) {
        fmt::print("{:2} squared is {:2}\n", n, n * n);
    }
}
