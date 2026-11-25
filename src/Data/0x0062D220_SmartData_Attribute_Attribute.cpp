#include "AbilityGUIInfo.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0062D220
template<>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<AbilityGUIInfo*>& value) : InternalStorage<ECBase::ECDynArray<AbilityGUIInfo*>>(value)
{
}
