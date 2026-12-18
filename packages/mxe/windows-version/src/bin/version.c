#include <stdio.h>
#include <zlib.h>

#ifndef _WIN32
#error Build this example with --target x86_64-w64-mingw32.static
#endif

int main(void)
{
    printf("Windows zlib %s\n", zlibVersion());
    return 0;
}
