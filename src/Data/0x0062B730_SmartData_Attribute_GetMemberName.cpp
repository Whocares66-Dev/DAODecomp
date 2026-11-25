#include "AbilityInstance.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0062B730
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance*>>::GetMemberName(GetValueAddress(), key);
}
