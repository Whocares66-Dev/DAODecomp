#include "CCPlaceable.h"
// keeps its own CCPlaceable: C2065 'field_0x42C' : undeclared identifier

// FUNCTION: 0x00750ED0
int CCPlaceable::IsPickable()
{
    int result = 1;
    if (interactive != 0) {
        if (roomSeenState == result)
            return result;
    }
    return 0;
}
