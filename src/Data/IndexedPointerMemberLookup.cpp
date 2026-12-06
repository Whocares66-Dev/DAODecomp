// Pure Bucket A SmartData cluster 0x007AE9D0..0x007AEA70 (2 fns).
#include "PCH/DataPCH.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "PartyTactics.h"
#include <new>

// FUNCTION: 0x007AE9D0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry *> >::GetMemberName(
    ECBase::ECDynArray<PartyTacticEntry *> *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From
// src/Data/0x007AEA70_SmartData_PointerArrayMemberIteratorImpl_GetValue.cpp
// FUNCTION: 0x007AEA70
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >::GetValue()
{
    PartyTacticEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
} // namespace SmartData

void ConstructPointerArrayIterator38(void *storage)
{
    new (storage) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >;
}
