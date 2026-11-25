class CCObject;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EFC20
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject*>>::GetMemberName(ECBase::ECDynArray<CCObject*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
