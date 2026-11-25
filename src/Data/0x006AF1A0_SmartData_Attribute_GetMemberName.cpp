#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class EffectGUIInfo;

// FUNCTION: 0x006AF1A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo*> >::GetMemberName(GetValueAddress(), key);
}