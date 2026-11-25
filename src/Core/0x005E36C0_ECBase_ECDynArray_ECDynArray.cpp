#include <vector>
#include "ECBase/ECDynArray.h"

struct Elem8 { int a, b; Elem8() : a(0), b(0) {} };

// FUNCTION: 0x005E36C0
template<> ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0) resize(count, Elem8());
}

