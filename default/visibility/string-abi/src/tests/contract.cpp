#include <api/api.h>

int main()
{
    static_assert(_GLIBCXX_USE_CXX11_ABI == 0);
    return label() == "ready" ? 0 : 1;
}
