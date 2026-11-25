class CCreatureAttribute;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006AEDD0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*>>::GetMemberName(ECBase::ECDynArray<CCreatureAttribute*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
