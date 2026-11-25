class PartyTacticEntry;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x007AE9D0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry*>>::GetMemberName(ECBase::ECDynArray<PartyTacticEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
