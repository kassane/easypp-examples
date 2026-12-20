#include <api/api.h>
#include <cstdio>

int main()
{
    const int library = answer();
    const int client = PUBLIC_SETTING;
    std::printf("library=%d client=%d\n", library, client);
    return library == client ? 0 : 1;
}
