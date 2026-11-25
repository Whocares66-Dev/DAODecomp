class MapLocation;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x007C6C30
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation*>>::GetMemberName(ECBase::ECDynArray<MapLocation*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
