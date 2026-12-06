#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

using SmartData::Attribute;

// FUNCTION: 0x005E06A0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Attribute<int> >::At(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<Attribute<int> >::*const g_emit_AttrInt_At)(unsigned int) =
    &ECBase::ECDynArray<Attribute<int> >::At;
