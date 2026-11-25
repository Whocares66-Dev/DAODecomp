#include "ECBase/ECDynArray.h"
struct Elem8 { int a, b; Elem8() : a(0) {} };
struct Guard { Guard() {} ~Guard(); };

// FUNCTION: 0x0054C810 ECBase::ECDynArray<Elem8>::ECDynArray
template ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count);
