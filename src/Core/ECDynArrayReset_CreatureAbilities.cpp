#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "AbilityInstance.h"

typedef ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >
    AbilityInstanceArray;
template <> __forceinline AbilityInstanceArray::~ECDynArray()
{
}

// FUNCTION: 0x0062E250 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>>>
template void SmartData::ArrayFromText<AbilityInstanceArray>(void *, AbilityInstanceArray *);
