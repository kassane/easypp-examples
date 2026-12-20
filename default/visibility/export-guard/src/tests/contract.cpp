#include <api/api.h>

#ifdef api_EXPORTS
#error The export definition reached a client
#endif

int main()
{
    return answer() == 42 ? 0 : 1;
}
