#include "PCH/CorePCH.h"
#include <utility>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x005B7170
template <>
inline __declspec(noinline) void *ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> >::At(
    unsigned int index)
{
    return GetOrDefault(index);
}
extern __declspec(selectany) void *(
    ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> >::*const g_emit_ECStringPair_At)(unsigned int) =
    &ECBase::ECDynArray<std::pair<ECBase::ECString, ECBase::ECString> >::At;
