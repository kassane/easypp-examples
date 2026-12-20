#include "api.h"

int answer()
{
#ifdef api_EXPORTS
    return detail_value;
#else
    return 42;
#endif
}
