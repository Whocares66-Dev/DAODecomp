#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class Tutorial;

// FUNCTION: 0x00693820
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial*> >::GetMemberName(GetValueAddress(), key);
}