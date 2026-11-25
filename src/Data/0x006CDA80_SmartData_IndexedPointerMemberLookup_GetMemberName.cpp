class HeroInfo;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006CDA80
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo*>>::GetMemberName(ECBase::ECDynArray<HeroInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
