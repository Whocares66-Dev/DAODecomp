class MapTravelPoint;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x007C69C0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint*>>::GetMemberName(ECBase::ECDynArray<MapTravelPoint*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
