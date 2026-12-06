#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <vector>

// Defined in ECDynArray_ContentManager.cpp (0x004AC430); kept out of line here so 0x005E6B00 is unambiguous.
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECDynArray &);

// FUNCTION: 0x005E6B00 ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray
template ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(const ECDynArray &);
