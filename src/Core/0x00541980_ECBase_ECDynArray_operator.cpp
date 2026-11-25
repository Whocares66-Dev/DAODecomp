// ECDynArray<unsigned int>::operator= (one body for 4-byte elements: ECDynArray<unsigned int>::Reset 0x004ACB30 and
// Attribute<ECDynArray<int>>::Set 0x004ACA00 call it; it calls std::vector<unsigned int>::operator= 0x0048D870), the
// header's template body instantiated here.
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x00541980 ECBase::ECDynArray<unsigned int>::operator=
template ECBase::ECDynArray<unsigned int>& ECBase::ECDynArray<unsigned int>::operator=(const ECBase::ECDynArray<unsigned int>&);
