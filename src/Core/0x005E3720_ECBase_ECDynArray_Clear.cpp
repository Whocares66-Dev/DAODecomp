#include "ECBase/ECDynArray.h"
#include <vector>

struct Elem8 { int a; int b; Elem8() : a(0), b(0) {} };



// FUNCTION: 0x005E3720 ECBase::ECDynArray<Elem8>::Clear
template void ECBase::ECDynArray<Elem8>::Clear(bool release);
