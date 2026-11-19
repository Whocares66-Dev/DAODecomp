#include <CCPlaceable.h>

// FUNCTION: 0x0067A670
int CCPlaceable::BlocksSight()
{
    if (baseType != 1 && baseType != 8)
        return 0;
    return 1;
}
