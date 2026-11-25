class Alert;
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x006288C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert*>>::GetMemberName(GetValueAddress(), key);
}
