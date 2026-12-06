#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x004AC430 ECBase::ECDynArray<ECBase::ECString>::ECDynArray
template ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECBase::ECDynArray<ECBase::ECString> &);

// FUNCTION: 0x004ACAC0 ECBase::ECDynArray<ECBase::ECString>::Reset
template void __cdecl ECBase::ECDynArray<ECBase::ECString>::Reset(int, void *);

// FUNCTION: 0x004ACB30 ECBase::ECDynArray<unsigned int>::Reset
template void __cdecl ECBase::ECDynArray<unsigned int>::Reset(int, void *);

// FUNCTION: 0x00541980 ECBase::ECDynArray<unsigned int>::operator=
