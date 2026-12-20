#include <api/api.h>

#ifdef PRIVATE_SETTING
#error The private SDK definition reached a client
#endif
#if __has_include(<probesdk/codec.h>)
#error The private SDK include path reached a client
#endif

int main()
{
    return answer() == 42 ? 0 : 1;
}
