class PartyPickerEntry;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x00632360
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*>>::GetMemberName(ECBase::ECDynArray<PartyPickerEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
