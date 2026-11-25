class PartyMemberApproval;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006324F0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval*>>::GetMemberName(ECBase::ECDynArray<PartyMemberApproval*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
