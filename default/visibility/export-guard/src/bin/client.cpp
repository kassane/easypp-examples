#include <api/api.h>
#include <cstdio>

#ifdef api_EXPORTS
#error The export definition reached a client
#endif

int main()
{
    const int library = answer();
    const int client = 42;
    std::printf("library=%d client=%d\n", library, client);
    return library == client ? 0 : 1;
}
