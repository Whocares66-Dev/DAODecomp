class CCWayPoint;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x007C3DE0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint*>>::GetMemberName(ECBase::ECDynArray<CCWayPoint*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
