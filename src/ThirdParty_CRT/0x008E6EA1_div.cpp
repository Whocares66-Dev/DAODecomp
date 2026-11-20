// Candidate for 0x008E6EA1 div. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.
#include <stdlib.h>

#pragma optimize("s", on)

// FUNCTION: 0x008E6EA1
div_t div(int numer, int denom)
{
    div_t result;
    result.quot = numer / denom;
    result.rem = numer % denom;
    if (numer < 0 && result.rem > 0) {
        result.quot++;
        result.rem -= denom;
    }
    return result;
}
