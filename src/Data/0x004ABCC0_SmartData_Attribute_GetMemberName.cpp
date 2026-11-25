#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class PRCOffer;

// FUNCTION: 0x004ABCC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer*> >::GetMemberName(GetValueAddress(), key);
}
