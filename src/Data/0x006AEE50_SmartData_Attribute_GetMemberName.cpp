#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class CCreatureAttribute;

// FUNCTION: 0x006AEE50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*> >::GetMemberName(GetValueAddress(), key);
}