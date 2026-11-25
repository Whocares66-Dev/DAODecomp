class ArmyInfo;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006FD3D0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo*>>::GetMemberName(ECBase::ECDynArray<ArmyInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
