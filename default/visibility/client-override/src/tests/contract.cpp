#include <api/api.h>

int main()
{
    static_assert(sizeof(Status) == 1);
    return status_size() == 1 ? 0 : 1;
}
