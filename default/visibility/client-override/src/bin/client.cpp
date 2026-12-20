#include <api/api.h>
#include <cstdio>

int main()
{
    const int library = status_size();
    const int client = static_cast<int>(sizeof(Status));
    std::printf("library=%d client=%d\n", library, client);
    return library == client ? 0 : 1;
}
