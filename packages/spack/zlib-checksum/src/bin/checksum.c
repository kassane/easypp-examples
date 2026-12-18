#include <stdio.h>
#include <zlib.h>

int main(void)
{
    const Bytef message[] = "123456789";
    uLong checksum = crc32(0, message, sizeof(message) - 1);
    printf("CRC32 = %08lx\n", checksum);
    return checksum != 0xcbf43926UL;
}
