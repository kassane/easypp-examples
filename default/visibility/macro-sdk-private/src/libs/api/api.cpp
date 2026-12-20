#include "api.h"

#if PUBLIC_SETTING == 42
#define DETAIL_HEADER "private/detail.h"
#include DETAIL_HEADER
#endif

int answer()
{
    return detail_value;
}
