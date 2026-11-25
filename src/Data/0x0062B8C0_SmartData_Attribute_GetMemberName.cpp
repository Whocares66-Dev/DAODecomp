#include "AbilityGUIInfo.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0062B8C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo*>>::GetMemberName(GetValueAddress(), key);
}
