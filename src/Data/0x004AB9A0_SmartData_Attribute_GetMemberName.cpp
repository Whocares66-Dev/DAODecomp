#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class PRCInstalledContent;

// FUNCTION: 0x004AB9A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent*> >::GetMemberName(GetValueAddress(), key);
}
