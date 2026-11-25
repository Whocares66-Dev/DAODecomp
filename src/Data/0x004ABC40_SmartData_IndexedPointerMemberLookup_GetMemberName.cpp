class PRCOffer;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x004ABC40
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer*>>::GetMemberName(ECBase::ECDynArray<PRCOffer*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
