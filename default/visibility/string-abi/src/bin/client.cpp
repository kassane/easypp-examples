#include <api/api.h>
#include <cstdio>

int main()
{
    const auto text = label();
    std::puts(text.c_str());
    return text == "ready" ? 0 : 1;
}
