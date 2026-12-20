#include <api/api.h>
#include <cstdio>

#ifdef PRIVATE_SETTING
#error The private SDK definition reached a client
#endif
#if __has_include(<probesdk/codec.h>)
#error The private SDK include path reached a client
#endif

int main()
{
    const int library = answer();
    const int client = 42;
    std::printf("library=%d client=%d\n", library, client);
    return library == client ? 0 : 1;
}
