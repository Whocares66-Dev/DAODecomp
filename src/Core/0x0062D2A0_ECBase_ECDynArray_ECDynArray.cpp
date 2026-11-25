#include <vector>
#include "ECBase/ECDynArray.h"
struct Elem8 { unsigned lo, hi; };


// FUNCTION: 0x0062D2A0
ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0) { Elem8 value = { 0, 0xffffffff }; resize(count, value); }
}

