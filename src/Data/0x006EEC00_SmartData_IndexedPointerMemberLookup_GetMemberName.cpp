class JournalEntry;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EEC00
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry*>>::GetMemberName(ECBase::ECDynArray<JournalEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
