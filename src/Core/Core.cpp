#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// The executable also has a separate string-array accessor COMDAT with a
// different default element.
// FUNCTION: 0x004560F0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<ECBase::ECString>::At(unsigned int index)
{
    return GetOrDefault(index);
}
extern __declspec(selectany) void *(ECBase::ECDynArray<ECBase::ECString>::*const g_emit_ECString_At)(unsigned int) =
    &ECBase::ECDynArray<ECBase::ECString>::At;
