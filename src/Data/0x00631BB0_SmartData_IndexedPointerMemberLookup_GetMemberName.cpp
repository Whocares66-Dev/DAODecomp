class CCCreature;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x00631BB0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature*>>::GetMemberName(ECBase::ECDynArray<CCCreature*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
