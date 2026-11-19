#include <CCPlaceable.h>

// FUNCTION: 0x007528C0
void* CCPlaceable::Clone()
{
    void* p = CloneObject();
    if (p != 0)
        return (char*)p + 0x18;
    return 0;
}
