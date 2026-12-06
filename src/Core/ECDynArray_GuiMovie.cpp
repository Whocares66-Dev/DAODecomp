#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

// The executable's folded Clear for 4-byte elements (one body shared by the
// ECDynArray<int>, <unsigned int> and <void *> callers).
// FUNCTION: 0x005198D0 ECBase::ECDynArray<unsigned long>::Clear
template void ECBase::ECDynArray<unsigned long>::Clear(bool);
