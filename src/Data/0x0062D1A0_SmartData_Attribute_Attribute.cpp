#include "AbilityInstance.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0062D1A0
template<>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<AbilityInstance*>& value) : InternalStorage<ECBase::ECDynArray<AbilityInstance*>>(value)
{
}
