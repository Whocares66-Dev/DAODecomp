class ChanterEntry;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EF770
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry*>>::GetMemberName(ECBase::ECDynArray<ChanterEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
